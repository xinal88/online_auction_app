#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#include "client_manager.h"
#include "protocol_header.h"
#include "network_utils.h"
#include "utils.h"

// Global head of the linked list for client contexts
static client_context_t *head = NULL;
// Mutex to protect access to the linked list
static pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

void client_manager_init() {
    // Already initialized statically by PTHREAD_MUTEX_INITIALIZER
    head = NULL;
    LOG_INFO(-1, "INIT", "Client manager initialized.");
}

client_context_t* client_manager_add(int sockfd) {
    client_context_t *new_client = (client_context_t *)malloc(sizeof(client_context_t));
    if (!new_client) {
        LOG_ERROR(-1, "ADD_CLIENT", "Failed to allocate client context: %s", strerror(errno));
        return NULL;
    }
    memset(new_client, 0, sizeof(client_context_t));
    new_client->sockfd = sockfd;
    new_client->user_id = -1; // Not authenticated yet
    new_client->room_id = -1; // Not in a room yet
    new_client->db_conn = NULL;

    pthread_mutex_lock(&clients_mutex);
    new_client->next = head;
    head = new_client;
    pthread_mutex_unlock(&clients_mutex);

    LOG_INFO(-1, "ADD_CLIENT", "Client %d added to manager.", sockfd);
    return new_client;
}

void client_manager_remove(int sockfd) {
    pthread_mutex_lock(&clients_mutex);
    client_context_t *current = head;
    client_context_t *prev = NULL;

    while (current != NULL) {
        if (current->sockfd == sockfd) {
            if (prev == NULL) {
                head = current->next;
            } else {
                prev->next = current->next;
            }
            LOG_INFO(current->user_id, "REMOVE_CLIENT", "Client %d removed from manager.", sockfd);
            free(current);
            break;
        }
        prev = current;
        current = current->next;
    }
    pthread_mutex_unlock(&clients_mutex);
}

// Internal function that assumes the caller already holds the mutex lock.
static client_context_t* _client_manager_get_nolock(int sockfd) {
    client_context_t *current = head;
    while (current != NULL) {
        if (current->sockfd == sockfd) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

client_context_t* client_manager_get(int sockfd) {
    pthread_mutex_lock(&clients_mutex);
    client_context_t* client = _client_manager_get_nolock(sockfd);
    pthread_mutex_unlock(&clients_mutex);
    return client;
}

client_context_t* client_manager_get_by_user_id(int32_t user_id, int except_sockfd) {
    pthread_mutex_lock(&clients_mutex);
    client_context_t *current = head;
    while (current != NULL) {
        if (current->user_id == user_id && current->sockfd != except_sockfd) {
            pthread_mutex_unlock(&clients_mutex);
            return current;
        }
        current = current->next;
    }
    pthread_mutex_unlock(&clients_mutex);
    return NULL;
}

void client_manager_update_user_id(int sockfd, int32_t user_id) {
    pthread_mutex_lock(&clients_mutex);
    client_context_t *client = _client_manager_get_nolock(sockfd);
    if (client) {
        client->user_id = user_id;
        LOG_INFO(user_id, "UPDATE_USER", "Client %d user_id updated to %d.", sockfd, user_id);
    }
    pthread_mutex_unlock(&clients_mutex);
}

void client_manager_update_room_id(int sockfd, int32_t room_id) {
    pthread_mutex_lock(&clients_mutex);
    client_context_t *client = _client_manager_get_nolock(sockfd);
    if (client) {
        client->room_id = room_id;
        LOG_INFO(client->user_id, "UPDATE_ROOM", "Client %d room_id updated to %d.", sockfd, room_id);
    }
    pthread_mutex_unlock(&clients_mutex);
}

void broadcast_to_room(int32_t room_id, MessageType type, const void* payload, uint32_t payload_size) {
    MessageHeader header;
    header.type = type;
    header.request_id = 0; // Broadcasts don't have a specific request_id
    header.payload_length = payload_size;

    pthread_mutex_lock(&clients_mutex);
    client_context_t *current = head;
    while (current != NULL) {
        if (current->room_id == room_id && current->sockfd != -1) {
            LOG_INFO(current->user_id, "BROADCAST", "Broadcasting message type %02x to client %d in room %d", type, current->sockfd, room_id);
            // Send header
            if (send_all(current->sockfd, &header, sizeof(MessageHeader)) <= 0) {
                LOG_ERROR(current->user_id, "BROADCAST", "Failed to send broadcast header to client %d: %s", current->sockfd, strerror(errno));
            }
            // Send payload
            if (payload_size > 0 && send_all(current->sockfd, payload, payload_size) <= 0) {
                LOG_ERROR(current->user_id, "BROADCAST", "Failed to send broadcast payload to client %d: %s", current->sockfd, strerror(errno));
            }
        }
        current = current->next;
    }
    pthread_mutex_unlock(&clients_mutex);
}

void broadcast_to_room_except(int32_t room_id, MessageType type, const void* payload, uint32_t payload_size, int excluded_sockfd) {
    MessageHeader header;
    header.type = type;
    header.request_id = 0;
    header.payload_length = payload_size;

    pthread_mutex_lock(&clients_mutex);
    client_context_t *current = head;
    while (current != NULL) {
        if (current->room_id == room_id && current->sockfd != -1 && current->sockfd != excluded_sockfd) {
            LOG_INFO(current->user_id, "BROADCAST_EXCEPT", "Broadcasting message type %02x to client %d in room %d (excluding %d)", type, current->sockfd, room_id, excluded_sockfd);
            if (send_all(current->sockfd, &header, sizeof(MessageHeader)) <= 0) {
                LOG_ERROR(current->user_id, "BROADCAST_EXCEPT", "Failed to send broadcast header to client %d: %s", current->sockfd, strerror(errno));
            }
            if (payload_size > 0 && send_all(current->sockfd, payload, payload_size) <= 0) {
                LOG_ERROR(current->user_id, "BROADCAST_EXCEPT", "Failed to send broadcast payload to client %d: %s", current->sockfd, strerror(errno));
            }
        }
        current = current->next;
    }
    pthread_mutex_unlock(&clients_mutex);
}

void client_manager_for_each_user_session(int32_t user_id, void (*callback)(client_context_t*, void*), void *arg) {
    pthread_mutex_lock(&clients_mutex);
    client_context_t *current = head;
    while (current != NULL) {
        if (current->user_id == user_id) {
            callback(current, arg);
        }
        current = current->next;
    }
    pthread_mutex_unlock(&clients_mutex);
}
