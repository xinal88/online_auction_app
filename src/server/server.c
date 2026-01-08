#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include "protocol.h"
#include "network_utils.h" 
#include "handler/auth_service.h"
#include "handler/account_service.h"
#include "handler/out_service.h" 
#include "handler/in_service.h"
#include "client_manager.h" 
#include "utils.h"
#include "db_adapter.h"
#include "auction_timer.h"

#define PORT 8888
#define MAX_CLIENTS 100

// Removed client_t struct as client_context_t from client_manager.h will be used

void *client_handler(void *arg) {
    client_context_t *cli_ctx = (client_context_t *)arg;
    int sockfd = cli_ctx->sockfd;
    
    // Detach thread to automatically release resources when done
    pthread_detach(pthread_self());

    MessageHeader header;
    
    while (1) {
        int n = recv_all(sockfd, &header, sizeof(MessageHeader));
        if (n <= 0) {
            break; // Client disconnected
        }
        uint32_t current_req_id = header.request_id;

        // STEP B: Based on header.type, proceed to read the Payload
        switch (header.type) {
            // ==========================================
            // GROUP 1: AUTHENTICATION (0x01-0x0F)
            // ==========================================
            case LOGIN_REQ:
                handle_login(cli_ctx, current_req_id);
                break;
            case REGISTER_REQ:
                handle_register(cli_ctx, current_req_id);
                break;

            // ==========================================
            // GROUP 2: ACCOUNT MANAGEMENT (0x10-0x1F)
            // ==========================================
            case DEPOSIT_REQ: // Deposit logic
                handle_deposit(cli_ctx, current_req_id); 
                break;
            case REDEEM_REQ: 
                handle_redeem(cli_ctx, current_req_id);
                break;
            case VIEW_HISTORY_REQ:
                handle_view_history(cli_ctx, current_req_id);
                break;
            case GET_USER_INFO_REQ:
                handle_get_user_info(cli_ctx, current_req_id);
                break;
            case UPDATE_USER_INFO_REQ:
                handle_update_user_info(cli_ctx, current_req_id);
                break;

            // ==========================================
            // GROUP 3: OUTSIDE-ROOM ACTIONS (0x20-0x3F)
            // ==========================================
            case JOIN_ROOM_REQ:
                handle_join_auction_room(cli_ctx, current_req_id);
                break;
            case LEAVE_ROOM_REQ:
                handle_leave_auction_room(cli_ctx, current_req_id);
                break;
            case LIST_ROOMS_REQ:
                handle_list_auction_rooms(cli_ctx, current_req_id);
                break;
            case SEARCH_ROOM_BY_NAME_REQ:
                handle_search_rooms_by_name(cli_ctx, current_req_id);
                break;
            case SEARCH_ITEM_REQ:
                handle_search_item(cli_ctx, current_req_id);
                break;
            case SEARCH_ITEM_BY_TIME_REQ:
                handle_search_item_by_time(cli_ctx, current_req_id);
                break;
            case CREATE_ROOM_REQ:
                handle_create_auction_room(cli_ctx, current_req_id);
                break;

            // ==========================================
            // GROUP 4: IN-ROOM ACTIONS (0x40-0x5F)
            // ==========================================
            case VIEW_ITEMS_REQ:
                handle_view_items(cli_ctx, current_req_id);
                break;
            case BID_REQ:
                handle_bid(cli_ctx, current_req_id);
                break;
            case BUY_NOW_REQ:
                handle_buy_now(cli_ctx, current_req_id);
                break;
            case CHAT_REQ:
                handle_chat(cli_ctx, current_req_id);
                break;
            case CREATE_ITEM_REQ:
                handle_create_item(cli_ctx, current_req_id);
                break;
            case DELETE_ITEM_REQ:
                handle_delete_item(cli_ctx, current_req_id);
                break;
            case START_AUCTION_REQ:
                handle_start_auction(cli_ctx, current_req_id);
                break;

            default:
                LOG_WARN(cli_ctx->user_id, "UNKNOWN_MESSAGE", "Received unknown message type: 0x%02x", header.type);
        }
    }
    
    // Cleanup resources for the disconnected client
    LOG_INFO(cli_ctx->user_id, "DISCONNECT", "Client %d disconnected. Cleaning up resources.", sockfd);
    
    // Ensure user is removed from any room in the DB
    if (cli_ctx->user_id > 0 && cli_ctx->room_id != -1) {
         LOG_INFO(cli_ctx->user_id, "CLEANUP", "Cleaning up room membership for user %d in room %d", cli_ctx->user_id, cli_ctx->room_id);
         // Note: We can't easily broadcast here without duplicating the 'UserLeftNotify' logic, 
         // but we MUST ensure the DB is consistent.
         db_leave_room(cli_ctx->db_conn, cli_ctx->user_id, cli_ctx->room_id);
         
         // Ideally, we should also broadcast a USER_LEFT_NOTIFY here so other clients update their UI.
         // Re-implementing simplified broadcast logic:
         char username[50];
         if (db_get_username_by_id(cli_ctx->db_conn, cli_ctx->user_id, username, sizeof(username))) {
             UserLeftNotify notify;
             notify.user_id = cli_ctx->user_id;
             notify.room_id = cli_ctx->room_id;
             strncpy(notify.username, username, sizeof(notify.username) - 1);
             notify.username[sizeof(notify.username) - 1] = '\0';
             broadcast_to_room(cli_ctx->room_id, USER_LEFT_NOTIFY, &notify, sizeof(UserLeftNotify));
         }
    }

    db_cleanup(cli_ctx->db_conn);
    close(sockfd);
    client_manager_remove(sockfd);
    return NULL;
}


int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;

    // Initialize client manager
    client_manager_init();
    
    // Initialize auction timer
    PGconn *timer_db_conn = db_init("postgresql://trung:123@localhost/auction");
    if (timer_db_conn == NULL) {
        LOG_ERROR(-1, "DB_CONNECTION", "Failed to create database connection for timer thread.");
        exit(EXIT_FAILURE);
    }
    auction_timer_init(timer_db_conn);
    
    // Global database initialization is REMOVED.
    // Each thread will have its own connection.

    // 1. Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        LOG_ERROR(-1, "SOCKET_CREATION", "Socket creation failed: %s", strerror(errno));
        exit(EXIT_FAILURE);
    }

    // 2. Assign options (Avoid "Address already in use" error)
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        LOG_ERROR(-1, "SETSOCKOPT", "Setsockopt failed: %s", strerror(errno));
        exit(EXIT_FAILURE);
    }

    // 3. Bind address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        LOG_ERROR(-1, "BIND", "Bind failed: %s", strerror(errno));
        exit(EXIT_FAILURE);
    }

    // 4. Listen
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        LOG_ERROR(-1, "LISTEN", "Listen failed: %s", strerror(errno));
        exit(EXIT_FAILURE);
    }

    LOG_INFO(-1, "STARTUP", "Server is listening on port %d", PORT);

    // 4. Listen
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
    // 5. Connection acceptance loop
        new_socket = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (new_socket < 0) {
            LOG_ERROR(-1, "ACCEPT", "Accept failed: %s", strerror(errno));
            continue;
        }

        LOG_INFO(-1, "NEW_CONNECTION", "New connection: Socket %d", new_socket);

        client_context_t *cli_ctx = client_manager_add(new_socket);
        if (!cli_ctx) {
            close(new_socket);
            continue;
        }
        
        // Create a new database connection FOR THIS CLIENT
        cli_ctx->db_conn = db_init("postgresql://trung:123@localhost/auction");
        if (cli_ctx->db_conn == NULL) {
            LOG_ERROR(-1, "DB_CONNECTION", "Failed to create database connection for client %d", new_socket);
            client_manager_remove(new_socket);
            close(new_socket);
            continue; // Skip creating the thread
        }


        pthread_t tid;
        if (pthread_create(&tid, NULL, client_handler, (void*)cli_ctx) != 0) {
            LOG_ERROR(-1, "THREAD_CREATION", "Thread creation failed: %s", strerror(errno));
            db_cleanup(cli_ctx->db_conn); // Clean up DB conn if thread fails
            client_manager_remove(new_socket);
            close(new_socket);
        }
    }
    // Global cleanup is no longer needed here
    return 0;
}
