#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "out_service.h"
#include "protocol.h"
#include "protocol_payloads.h"
#include "db_adapter.h"
#include "client_manager.h"
#include "utils.h"
#include "network_utils.h"

static bool execute_leave_room(client_context_t *cli_ctx, int32_t room_id) {
    if (db_leave_room(cli_ctx->db_conn, cli_ctx->user_id, room_id)) {
        // 1. Get username for notification
        char username[50];
        if (!db_get_username_by_id(cli_ctx->db_conn, cli_ctx->user_id, username, sizeof(username))) {
            strncpy(username, "Unknown", sizeof(username));
        }

        // 2. Broadcast to the room that user left
        UserLeftNotify notify;
        notify.user_id = cli_ctx->user_id;
        notify.room_id = room_id;
        strncpy(notify.username, username, sizeof(notify.username) - 1);
        notify.username[sizeof(notify.username) - 1] = '\0';
        
        broadcast_to_room_except(room_id, USER_LEFT_NOTIFY, &notify, sizeof(UserLeftNotify), cli_ctx->sockfd);

        // 3. Update client context
        client_manager_update_room_id(cli_ctx->sockfd, -1);

        return true;
    }
    return false;
}

static bool perform_join_room(client_context_t *cli_ctx, int32_t room_id) {
    if (db_join_room(cli_ctx->db_conn, cli_ctx->user_id, room_id)) {
        client_manager_update_room_id(cli_ctx->sockfd, room_id);
        return true;
    }
    return false;
}

// handle create room
void handle_create_auction_room(client_context_t *cli_ctx, uint32_t request_id) {
    CreateRoomReq payload;
    CreateRoomRes res_payload;
    memset(&res_payload, 0, sizeof(CreateRoomRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(CreateRoomReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive create room payload or client disconnected.");
        return;
    }

    client_context_t *other_session = client_manager_get_by_user_id(cli_ctx->user_id, cli_ctx->sockfd);
    if (cli_ctx->room_id != -1 || (other_session && other_session->room_id != -1)) {
        res_payload.status = 1;
        strncpy(res_payload.message, "You are already in a room. Please leave the current room to create a new one.", sizeof(res_payload.message) - 1);
        res_payload.room_id = 0;
        send_response(cli_ctx->sockfd, CREATE_ROOM_RES, request_id, &res_payload, sizeof(CreateRoomRes));
        return;
    }

    int32_t room_id = db_create_room(cli_ctx->db_conn, payload.name, payload.description, cli_ctx->user_id, payload.room_type, payload.pin); // Use cli_ctx->user_id

    if (room_id > 0) {
        res_payload.status = 0;
        strncpy(res_payload.message, "Room created successfully", sizeof(res_payload.message) - 1);
        res_payload.room_id = room_id;
        
        // Automatically join the user to the created room
        if (!perform_join_room(cli_ctx, room_id)) {
            LOG_ERROR(cli_ctx->user_id, "AUTO_JOIN_FAILED", "CRITICAL: Failed to auto-join user %d to newly created room %d.", cli_ctx->user_id, room_id);
        }

    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to create room", sizeof(res_payload.message) - 1);
        res_payload.room_id = 0;
    }
    send_response(cli_ctx->sockfd, CREATE_ROOM_RES, request_id, &res_payload, sizeof(CreateRoomRes));
}

void handle_list_auction_rooms(client_context_t *cli_ctx, uint32_t request_id) {
    ListRoomsReq payload;
    ListRoomsRes res_payload;
    memset(&res_payload, 0, sizeof(ListRoomsRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(ListRoomsReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive list rooms payload or client disconnected.");
        return;
    }

    PGresult* res = NULL;
    if (db_get_active_rooms(cli_ctx->db_conn, &res)) {
        int num_rooms = PQntuples(res);
        res_payload.status = 0;
        strncpy(res_payload.message, "Rooms retrieved successfully", sizeof(res_payload.message) - 1);
        res_payload.count = num_rooms;
        
        // 1. Send the initial response with the count
        send_response(cli_ctx->sockfd, LIST_ROOMS_RES, request_id, &res_payload, sizeof(ListRoomsRes));
        
        // 2. If there are rooms, send each one as a separate notification
        if (num_rooms > 0) {
            for (int i = 0; i < num_rooms; i++) {
                RoomInfo item_payload;
                memset(&item_payload, 0, sizeof(RoomInfo));

                // Populate the payload from the database result
                item_payload.room_id = atoi(PQgetvalue(res, i, 0));
                strncpy(item_payload.name, PQgetvalue(res, i, 1), sizeof(item_payload.name) - 1);
                strncpy(item_payload.description, PQgetvalue(res, i, 2), sizeof(item_payload.description) - 1);
                item_payload.created_by = atoi(PQgetvalue(res, i, 3));
                // Skip image_url from DB (index 4) - RoomInfo doesn't have this field
                item_payload.is_active = 1;

                // Fetch user count for this room
                char room_id_str[32];
                snprintf(room_id_str, sizeof(room_id_str), "%d", item_payload.room_id);
                const char* paramValues[] = { room_id_str };
                
                PGresult* count_res = PQexecParams(cli_ctx->db_conn,
                    "SELECT COUNT(*) FROM user_rooms WHERE room_id = $1 AND is_active = true",
                    1, NULL, paramValues, NULL, NULL, 0);

                if (PQresultStatus(count_res) == PGRES_TUPLES_OK && PQntuples(count_res) > 0) {
                    item_payload.user_count = atoi(PQgetvalue(count_res, 0, 0));
                } else {
                    item_payload.user_count = 0;
                }
                PQclear(count_res);
                
                // Manually create and send the notification message for each item
                MessageHeader item_header;
                item_header.type = ROOM_INFO_NOTIFY;
                item_header.request_id = request_id; // Keep same request_id for context
                item_header.payload_length = sizeof(RoomInfo);
                
                if (send_all(cli_ctx->sockfd, &item_header, sizeof(MessageHeader)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_ROOM_INFO", "Failed to send room info header: %s", strerror(errno));
                    break; 
                }
                if (send_all(cli_ctx->sockfd, &item_payload, sizeof(RoomInfo)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_ROOM_INFO", "Failed to send room info payload: %s", strerror(errno));
                    break; 
                }
            }
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to retrieve rooms", sizeof(res_payload.message) - 1);
        res_payload.count = 0;
        send_response(cli_ctx->sockfd, LIST_ROOMS_RES, request_id, &res_payload, sizeof(ListRoomsRes));
    }
    if (res) PQclear(res);
}
void handle_search_rooms_by_name(client_context_t *cli_ctx, uint32_t request_id) {
    SearchRoomByNameReq payload;
    ListRoomsRes res_payload;
    memset(&res_payload, 0, sizeof(ListRoomsRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(SearchRoomByNameReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive search rooms by name payload or client disconnected.");
        return;
    }
    payload.query[sizeof(payload.query) - 1] = '\0';

    PGresult* res = NULL;
    if (db_search_rooms_by_name(cli_ctx->db_conn, payload.query, &res)) {
        int num_rooms = PQntuples(res);
        res_payload.status = 0;
        strncpy(res_payload.message, "Rooms retrieved successfully", sizeof(res_payload.message) - 1);
        res_payload.count = num_rooms;
        
        send_response(cli_ctx->sockfd, LIST_ROOMS_RES, request_id, &res_payload, sizeof(ListRoomsRes));
        
        if (num_rooms > 0) {
            for (int i = 0; i < num_rooms; i++) {
                RoomInfo item_payload;
                memset(&item_payload, 0, sizeof(RoomInfo));

                item_payload.room_id = atoi(PQgetvalue(res, i, 0));
                strncpy(item_payload.name, PQgetvalue(res, i, 1), sizeof(item_payload.name) - 1);
                strncpy(item_payload.room_type, PQgetvalue(res, i, 2), sizeof(item_payload.room_type) - 1);
                strncpy(item_payload.description, PQgetvalue(res, i, 3), sizeof(item_payload.description) - 1);
                item_payload.created_by = atoi(PQgetvalue(res, i, 4));
                item_payload.is_active = 1;

                char room_id_str[32];
                snprintf(room_id_str, sizeof(room_id_str), "%d", item_payload.room_id);
                const char* paramValues[] = { room_id_str };
                
                PGresult* count_res = PQexecParams(cli_ctx->db_conn,
                    "SELECT COUNT(*) FROM user_rooms WHERE room_id = $1 AND is_active = true",
                    1, NULL, paramValues, NULL, NULL, 0);

                if (PQresultStatus(count_res) == PGRES_TUPLES_OK && PQntuples(count_res) > 0) {
                    item_payload.user_count = atoi(PQgetvalue(count_res, 0, 0));
                } else {
                    item_payload.user_count = 0;
                }
                PQclear(count_res);
                
                MessageHeader item_header;
                item_header.type = ROOM_INFO_NOTIFY;
                item_header.request_id = request_id;
                item_header.payload_length = sizeof(RoomInfo);
                
                if (send_all(cli_ctx->sockfd, &item_header, sizeof(MessageHeader)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_ROOM_INFO", "Failed to send room info header: %s", strerror(errno));
                    break; 
                }
                if (send_all(cli_ctx->sockfd, &item_payload, sizeof(RoomInfo)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_ROOM_INFO", "Failed to send room info payload: %s", strerror(errno));
                    break;
                }
            }
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to retrieve rooms", sizeof(res_payload.message) - 1);
        res_payload.count = 0;
        send_response(cli_ctx->sockfd, LIST_ROOMS_RES, request_id, &res_payload, sizeof(ListRoomsRes));
    }
    if (res) PQclear(res);
}

void handle_search_item(client_context_t *cli_ctx, uint32_t request_id) {
    SearchItemReq payload;
    SearchItemRes res_payload;
    memset(&res_payload, 0, sizeof(SearchItemRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(SearchItemReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive search item payload or client disconnected.");
        return;
    }
    payload.query[sizeof(payload.query) - 1] = '\0';

    PGresult* res = NULL;
    if (db_search_items(cli_ctx->db_conn, payload.query, &res)) {
        int num_items = PQntuples(res);
        res_payload.status = 0;
        strncpy(res_payload.message, "Search successful", sizeof(res_payload.message) - 1);
        res_payload.count = num_items;
        
        send_response(cli_ctx->sockfd, SEARCH_ITEM_RES, request_id, &res_payload, sizeof(SearchItemRes));
        
        if (num_items > 0) {
            for (int i = 0; i < num_items; i++) {
                ItemInfo item_payload;
                memset(&item_payload, 0, sizeof(ItemInfo));

                item_payload.item_id = atoi(PQgetvalue(res, i, 0));
                strncpy(item_payload.item_name, PQgetvalue(res, i, 1), sizeof(item_payload.item_name) - 1);
                strncpy(item_payload.description, PQgetvalue(res, i, 2), sizeof(item_payload.description) - 1);
                // Skip starting_price (index 3) - ItemInfo doesn't have this field
                item_payload.current_price = atoll(PQgetvalue(res, i, 4));
                item_payload.buy_now_price = atoll(PQgetvalue(res, i, 5));
                strncpy(item_payload.status, PQgetvalue(res, i, 6), sizeof(item_payload.status) - 1);
                item_payload.room_id = atoi(PQgetvalue(res, i, 7));
                item_payload.remaining_sec = 0;
                item_payload.image_url[0] = '\0'; // Empty image URL

                MessageHeader item_header;
                item_header.type = ITEM_INFO_NOTIFY;
                item_header.request_id = request_id;
                item_header.payload_length = sizeof(ItemInfo);
                
                if (send_all(cli_ctx->sockfd, &item_header, sizeof(MessageHeader)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_ITEM_INFO", "Failed to send item info header: %s", strerror(errno));
                    break; 
                }
                if (send_all(cli_ctx->sockfd, &item_payload, sizeof(ItemInfo)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_ITEM_INFO", "Failed to send item info payload: %s", strerror(errno));
                    break;
                }
            }
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to execute search", sizeof(res_payload.message) - 1);
        res_payload.count = 0;
        send_response(cli_ctx->sockfd, SEARCH_ITEM_RES, request_id, &res_payload, sizeof(SearchItemRes));
    }
    if (res) PQclear(res);
}

void handle_search_item_by_time(client_context_t *cli_ctx, uint32_t request_id) {
    SearchItemByTimeReq payload;
    SearchItemRes res_payload;
    memset(&res_payload, 0, sizeof(SearchItemRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(SearchItemByTimeReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive search item by time payload or client disconnected.");
        return;
    }
    payload.start_time[sizeof(payload.start_time) - 1] = '\0';
    payload.end_time[sizeof(payload.end_time) - 1] = '\0';

    PGresult* res = NULL;
    if (db_search_items_by_time(cli_ctx->db_conn, payload.start_time, payload.end_time, &res)) {
        int num_items = PQntuples(res);
        res_payload.status = 0;
        strncpy(res_payload.message, "Search successful", sizeof(res_payload.message) - 1);
        res_payload.count = num_items;
        
        send_response(cli_ctx->sockfd, SEARCH_ITEM_BY_TIME_RES, request_id, &res_payload, sizeof(SearchItemRes));
        
        if (num_items > 0) {
            for (int i = 0; i < num_items; i++) {
                ItemInfo item_payload;
                memset(&item_payload, 0, sizeof(ItemInfo));

                item_payload.item_id = atoi(PQgetvalue(res, i, 0));
                strncpy(item_payload.item_name, PQgetvalue(res, i, 1), sizeof(item_payload.item_name) - 1);
                strncpy(item_payload.description, PQgetvalue(res, i, 2), sizeof(item_payload.description) - 1);
                // Skip starting_price (index 3) - ItemInfo doesn't have this field
                item_payload.current_price = atoll(PQgetvalue(res, i, 4));
                item_payload.buy_now_price = atoll(PQgetvalue(res, i, 5));
                strncpy(item_payload.status, PQgetvalue(res, i, 6), sizeof(item_payload.status) - 1);
                item_payload.room_id = atoi(PQgetvalue(res, i, 7));
                item_payload.remaining_sec = 0;
                item_payload.image_url[0] = '\0'; // Empty image URL

                MessageHeader item_header;
                item_header.type = ITEM_INFO_NOTIFY;
                item_header.request_id = request_id;
                item_header.payload_length = sizeof(ItemInfo);
                
                if (send_all(cli_ctx->sockfd, &item_header, sizeof(MessageHeader)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_ITEM_INFO", "Failed to send item info header: %s", strerror(errno));
                    break; 
                }
                if (send_all(cli_ctx->sockfd, &item_payload, sizeof(ItemInfo)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_ITEM_INFO", "Failed to send item info payload: %s", strerror(errno));
                    break;
                }
            }
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to execute search", sizeof(res_payload.message) - 1);
        res_payload.count = 0;
        send_response(cli_ctx->sockfd, SEARCH_ITEM_BY_TIME_RES, request_id, &res_payload, sizeof(SearchItemRes));
    }
    if (res) PQclear(res);
}

void handle_join_auction_room(client_context_t *cli_ctx, uint32_t request_id) {
    JoinRoomReq payload;
    JoinRoomRes res_payload;
    memset(&res_payload, 0, sizeof(JoinRoomRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(JoinRoomReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive join room payload or client disconnected.");
        return;
    }

    client_context_t *other_session = client_manager_get_by_user_id(cli_ctx->user_id, cli_ctx->sockfd);
    if (cli_ctx->room_id != -1 || (other_session && other_session->room_id != -1)) {
        res_payload.status = 1;
        strncpy(res_payload.message, "You are already in a room. Please leave the current room to join a new one.", sizeof(res_payload.message) - 1);
        res_payload.creator_id = 0;
        send_response(cli_ctx->sockfd, JOIN_ROOM_RES, request_id, &res_payload, sizeof(JoinRoomRes));
        return;
    }

    char room_type[10];
    char pin[7];
    if (db_get_room_info(cli_ctx->db_conn, payload.room_id, room_type, sizeof(room_type), pin, sizeof(pin))) {
        if (strcmp(room_type, "private") == 0) {
            if (strcmp(payload.pin, pin) != 0) {
                res_payload.status = 1;
                strncpy(res_payload.message, "Invalid PIN for private room.", sizeof(res_payload.message) - 1);
                send_response(cli_ctx->sockfd, JOIN_ROOM_RES, request_id, &res_payload, sizeof(JoinRoomRes));
                return;
            }
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Room not found.", sizeof(res_payload.message) - 1);
        send_response(cli_ctx->sockfd, JOIN_ROOM_RES, request_id, &res_payload, sizeof(JoinRoomRes));
        return;
    }

    // Try to join the room in the database
    if (perform_join_room(cli_ctx, payload.room_id)) {
        int32_t creator_id = -1;
        // After successfully joining, get the room's creator ID
        if (db_get_room_creator_id(cli_ctx->db_conn, payload.room_id, &creator_id)) {
            res_payload.status = 0;
            strncpy(res_payload.message, "Joined room successfully", sizeof(res_payload.message) - 1);
            res_payload.creator_id = creator_id;
        } else {
            res_payload.status = 1;
            strncpy(res_payload.message, "Joined room, but failed to get creator info.", sizeof(res_payload.message) - 1);
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to join room. User might already be in another room or room does not exist.", sizeof(res_payload.message) - 1);
    }
    send_response(cli_ctx->sockfd, JOIN_ROOM_RES, request_id, &res_payload, sizeof(JoinRoomRes));
}

void handle_leave_auction_room(client_context_t *cli_ctx, uint32_t request_id) {
    LeaveRoomReq payload;
    LeaveRoomRes res_payload;
    memset(&res_payload, 0, sizeof(LeaveRoomRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(LeaveRoomReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive leave room payload or client disconnected.");
        return;
    }

    if (execute_leave_room(cli_ctx, payload.room_id)) {
        res_payload.status = 0;
        strncpy(res_payload.message, "Left room successfully", sizeof(res_payload.message) - 1);
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to leave room. User might not be in this room.", sizeof(res_payload.message) - 1);
    }
    send_response(cli_ctx->sockfd, LEAVE_ROOM_RES, request_id, &res_payload, sizeof(LeaveRoomRes));
}
