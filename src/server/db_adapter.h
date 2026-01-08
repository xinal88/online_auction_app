#ifndef DB_ADAPTER_H
#define DB_ADAPTER_H

#include <libpq-fe.h>
#include <stdint.h>
#include <stdbool.h>

// Core
PGconn* db_init(const char* conninfo);
void db_cleanup(PGconn *conn);

// User operations
int32_t db_register_user(PGconn *conn, const char* username, const char* password_hash, const char* email, const char* bank_account, const char* bank_name);
int32_t db_login_user(PGconn *conn, const char* username, const char* password_hash, int32_t* user_id, int64_t* balance_vnd);
bool db_update_balance(PGconn *conn, int32_t user_id, int64_t vnd_change);
bool db_get_user_balance(PGconn *conn, int32_t user_id, int64_t* balance_vnd);
bool db_get_user_info(PGconn *conn, int32_t user_id, char* username, char* email, char* bank_account, char* bank_name, int64_t* balance);
bool db_update_user_info(PGconn *conn, int32_t user_id, const char* email, const char* bank_account, const char* bank_name);
bool db_get_username_by_id(PGconn *conn, int32_t user_id, char* username_buffer, size_t buffer_size);

// Room operations
int32_t db_create_room(PGconn *conn, const char* name, const char* desc, int32_t creator_id, const char* room_type, const char* pin);
bool db_get_room_info(PGconn *conn, int32_t room_id, char *room_type, int room_type_len, char *pin, int pin_len);
bool db_get_active_rooms(PGconn *conn, PGresult** res);        // Caller must PQclear()
bool db_search_rooms_by_name(PGconn *conn, const char* query, PGresult** res);
bool db_get_room_items(PGconn *conn, int32_t room_id, PGresult** res);
bool db_join_room(PGconn *conn, int32_t user_id, int32_t room_id);
bool db_leave_room(PGconn *conn, int32_t user_id, int32_t room_id);
bool db_get_room_creator_id(PGconn *conn, int32_t room_id, int32_t *creator_id);

// Item operations
bool db_search_items(PGconn *conn, const char* query, PGresult** res);
bool db_search_items_by_time(PGconn *conn, const char* start_time, const char* end_time, PGresult** res);
int32_t db_create_item(PGconn *conn, int32_t room_id, int32_t seller_id, const char* name, const char* desc,
                       int64_t start_price_vnd, int64_t buy_now_price_vnd, uint32_t duration_sec);
bool db_delete_item(PGconn *conn, int32_t item_id, int32_t user_id);
bool db_place_bid(PGconn *conn, int32_t item_id, int32_t bidder_id, int64_t bid_amount_vnd, int64_t* new_current_price_vnd);
bool db_buy_now(PGconn *conn, int32_t item_id, int32_t buyer_id, int64_t buy_now_price_vnd);
bool db_get_item_details(PGconn *conn, int32_t item_id, PGresult** res);
bool db_get_item_info(PGconn *conn, int32_t item_id, PGresult** res);
bool db_update_item_winner(PGconn *conn, int32_t item_id, int32_t winner_id, int64_t final_price_vnd);
bool db_get_highest_bidder(PGconn *conn, int32_t item_id, int32_t *winner_id, int64_t *final_price);
bool db_update_item_status(PGconn *conn, int32_t item_id, const char *status);
bool db_get_next_available_item(PGconn *conn, int32_t room_id, int32_t *item_id, uint32_t *duration_sec);

// Transaction & History
bool db_get_user_history(PGconn *conn, int32_t user_id, PGresult** res);

#endif
