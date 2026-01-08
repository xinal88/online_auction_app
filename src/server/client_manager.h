#ifndef CLIENT_MANAGER_H
#define CLIENT_MANAGER_H

#include <pthread.h>
#include <stdint.h>
#include <libpq-fe.h> // For PGconn
#include "../common/protocol.h"

// Struct to hold client-specific context
typedef struct client_context {
    int sockfd;
    int32_t user_id;
    int32_t room_id;
    PGconn* db_conn; // Per-thread database connection
    struct client_context *next;
} client_context_t;

// Function prototypes for client manager
void client_manager_init();
client_context_t* client_manager_add(int sockfd);
void client_manager_remove(int sockfd);
client_context_t* client_manager_get(int sockfd);
client_context_t* client_manager_get_by_user_id(int32_t user_id, int except_sockfd);
void client_manager_update_user_id(int sockfd, int32_t user_id);
void client_manager_update_room_id(int sockfd, int32_t room_id);
void broadcast_to_room(int32_t room_id, MessageType type, const void* payload, uint32_t payload_size);
void broadcast_to_room_except(int32_t room_id, MessageType type, const void* payload, uint32_t payload_size, int excluded_sockfd);
void client_manager_for_each_user_session(int32_t user_id, void (*callback)(client_context_t*, void*), void *arg);

#endif // CLIENT_MANAGER_H
