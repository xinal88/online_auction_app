#include "db_adapter.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>
#include "protocol_payloads.h"
#include <stdbool.h>
#include "utils.h"

PGconn* db_init(const char* conninfo)
{
    PGconn* conn = PQconnectdb(conninfo);
    if (PQstatus(conn) != CONNECTION_OK) {
        LOG_ERROR(-1, "DB_CONNECT", "DB Connection failed: %s", PQerrorMessage(conn));
        PQfinish(conn);
        return NULL;
    }
    LOG_INFO(-1, "DB_CONNECT", "Database connection created successfully");
    return conn;
}

void db_cleanup(PGconn *conn)
{
    if (conn) {
        PQfinish(conn);
    }
}

// === USER OPERATIONS ===
int32_t db_register_user(PGconn *conn, const char* username, const char* password_hash, const char* email, const char* bank_account, const char* bank_name)
{
    if (!conn || !username || !password_hash || !email) return -1;

    const char* paramValues[5] = { username, password_hash, email, bank_account, bank_name };
    PGresult* res = PQexecParams(conn,
        "INSERT INTO users (username, password_hash, email, bank_account, bank_name, balance) "
        "VALUES ($1, $2, $3, $4, $5, 0) RETURNING user_id",
        5, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        LOG_ERROR(-1, "DB_REGISTER", "Register failed: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    int32_t user_id = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    return user_id;
}

int32_t db_login_user(PGconn *conn, const char* username, const char* password_hash, int32_t* user_id, int64_t* balance)
{
    if (!conn || !username || !password_hash) return 0;

    const char* paramValues[2] = { username, password_hash };
    PGresult* res = PQexecParams(conn,
        "SELECT user_id, balance FROM users WHERE (username=$1 OR email=$1) AND password_hash=$2",
        2, NULL, paramValues, NULL, NULL, 0);

    if (PQntuples(res) == 0) {
        PQclear(res);
        return 0; // fail
    }
    *user_id = atoi(PQgetvalue(res, 0, 0));
    *balance = atoll(PQgetvalue(res, 0, 1));
    PQclear(res);

    char uid_str[32];
    snprintf(uid_str, sizeof(uid_str), "%d", *user_id);
    return 1; // success
}

bool db_update_balance(PGconn *conn, int32_t user_id, int64_t amount_change)
{
    if (!conn || user_id <= 0) return false;

    char uid_str[32], amt_str[64];
    snprintf(uid_str, sizeof(uid_str), "%d", user_id);
    snprintf(amt_str, sizeof(amt_str), "%" PRId64, amount_change);

    const char* paramValues[2] = { amt_str, uid_str };
    PGresult* res = PQexecParams(conn,
        "UPDATE users SET balance = balance + $1 WHERE user_id = $2 AND balance + $1 >= 0 "
        "RETURNING user_id",
        2, NULL, paramValues, NULL, NULL, 0);

    bool success = (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) > 0);
    PQclear(res);
    return success;
}

bool db_get_user_balance(PGconn *conn, int32_t user_id, int64_t* balance)
{
    if (!conn || user_id <= 0) return false;

    char query[128];
    snprintf(query, sizeof(query), "SELECT balance FROM users WHERE user_id = %d", user_id);
    PGresult* res = PQexec(conn, query);
    if (PQntuples(res) == 0) { PQclear(res); return false; }
    *balance = atoll(PQgetvalue(res, 0, 0));
    PQclear(res);
    return true;
}

bool db_get_user_info(PGconn *conn, int32_t user_id, char* username, char* email, char* bank_account, char* bank_name, int64_t* balance) {
    if (!conn || user_id <= 0) return false;

    char user_id_str[32];
    snprintf(user_id_str, sizeof(user_id_str), "%d", user_id);
    const char* paramValues[] = { user_id_str };

    PGresult* res = PQexecParams(conn,
        "SELECT username, email, bank_account, bank_name, balance FROM users WHERE user_id = $1",
        1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        LOG_ERROR(user_id, "DB_GET_USER_INFO", "db_get_user_info failed: %s", PQerrorMessage(conn));
        PQclear(res);
        return false;
    }

    if (username) strncpy(username, PQgetvalue(res, 0, 0), 50);
    if (email) strncpy(email, PQgetvalue(res, 0, 1), 100);
    if (bank_account) strncpy(bank_account, PQgetvalue(res, 0, 2), 50);
    if (bank_name) strncpy(bank_name, PQgetvalue(res, 0, 3), 100);
    if (balance) *balance = atoll(PQgetvalue(res, 0, 4));

    PQclear(res);
    return true;
}

bool db_update_user_info(PGconn *conn, int32_t user_id, const char* email, const char* bank_account, const char* bank_name) {
    if (!conn || user_id <= 0) return false;

    char user_id_str[32];
    snprintf(user_id_str, sizeof(user_id_str), "%d", user_id);
    
    const char* paramValues[4] = { email, bank_account, bank_name, user_id_str };
    
    PGresult* res = PQexecParams(conn,
        "UPDATE users SET email = $1, bank_account = $2, bank_name = $3 WHERE user_id = $4",
        4, NULL, paramValues, NULL, NULL, 0);

    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK);
    if (!success) {
        LOG_ERROR(user_id, "DB_UPDATE_USER_INFO", "db_update_user_info failed: %s", PQerrorMessage(conn));
    }
    PQclear(res);
    return success;
}

bool db_get_username_by_id(PGconn *conn, int32_t user_id, char* username_buffer, size_t buffer_size) {
    if (!conn || user_id <= 0 || !username_buffer) return false;

    char user_id_str[32];
    snprintf(user_id_str, sizeof(user_id_str), "%d", user_id);
    const char* paramValues[] = { user_id_str };

    PGresult* res = PQexecParams(conn,
        "SELECT username FROM users WHERE user_id = $1",
        1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        LOG_ERROR(user_id, "DB_GET_USERNAME", "db_get_username_by_id failed: %s", PQerrorMessage(conn));
        PQclear(res);
        return false;
    }

    strncpy(username_buffer, PQgetvalue(res, 0, 0), buffer_size - 1);
    username_buffer[buffer_size - 1] = '\0';

    PQclear(res);
    return true;
}

// === ROOM OPERATIONS ===
int32_t db_create_room(PGconn *conn, const char* name, const char* desc, int32_t creator_id, const char* room_type, const char* pin)
{
    if (!conn || !name || creator_id <= 0) return -1;

    char creator_str[32];
    snprintf(creator_str, sizeof(creator_str), "%d", creator_id);

    const char* paramValues[5] = { name, desc ? desc : "", creator_str, room_type, pin };
    PGresult* res = PQexecParams(conn,
        "INSERT INTO auction_rooms (room_name, description, created_by, room_type, pin) "
        "VALUES ($1, $2, $3, $4, $5) RETURNING room_id",
        5, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        LOG_ERROR(creator_id, "DB_CREATE_ROOM", "Create room failed: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    int32_t id = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    return id;
}

bool db_get_room_info(PGconn *conn, int32_t room_id, char *room_type, int room_type_len, char *pin, int pin_len) {
    if (!conn || room_id <= 0) return false;

    char room_id_str[32];
    snprintf(room_id_str, sizeof(room_id_str), "%d", room_id);
    const char* paramValues[] = { room_id_str };

    PGresult* res = PQexecParams(conn,
        "SELECT room_type, pin FROM auction_rooms WHERE room_id = $1",
        1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        PQclear(res);
        return false;
    }

    strncpy(room_type, PQgetvalue(res, 0, 0), room_type_len - 1);
    room_type[room_type_len - 1] = '\0';

    if (PQgetisnull(res, 0, 1)) {
        pin[0] = '\0';
    } else {
        strncpy(pin, PQgetvalue(res, 0, 1), pin_len - 1);
        pin[pin_len - 1] = '\0';
    }

    PQclear(res);
    return true;
}

bool db_get_active_rooms(PGconn *conn, PGresult** res)
{
    if (!conn) return false;
    *res = PQexec(conn,
        "SELECT room_id, room_name, description, created_by, '' as image_url FROM auction_rooms ORDER BY room_id");
    return (PQresultStatus(*res) == PGRES_TUPLES_OK);
}

bool db_search_rooms_by_name(PGconn *conn, const char* query, PGresult** res)
{
    if (!conn) return false;

    if (query && strlen(query) > 0) {
        const char *sql = "SELECT room_id, room_name, room_type, description, created_by FROM auction_rooms "
                          "WHERE room_name ILIKE $1 ORDER BY room_id";
        char param_val[102];
        snprintf(param_val, sizeof(param_val), "%%%s%%", query);
        const char *paramValues[1] = {param_val};
        *res = PQexecParams(conn, sql, 1, NULL, paramValues, NULL, NULL, 0);
    } else {
        *res = PQexec(conn, "SELECT room_id, room_name, room_type, description, created_by FROM auction_rooms ORDER BY room_id");
    }
    return (PQresultStatus(*res) == PGRES_TUPLES_OK);
}

bool db_get_room_items(PGconn *conn, int32_t room_id, PGresult** res)
{
    if (!conn || room_id <= 0) return false;

    char room_id_str[32];
    snprintf(room_id_str, sizeof(room_id_str), "%d", room_id);
    const char* paramValues[] = { room_id_str };

    const char* query =
        "SELECT item_id, item_name, description, starting_price, current_price, buy_now_price, "
        "status, created_by, queue_position FROM auction_items "
        "WHERE room_id=$1 ORDER BY created_at";
    
    *res = PQexecParams(conn, query, 1, NULL, paramValues, NULL, NULL, 0);
    return (PQresultStatus(*res) == PGRES_TUPLES_OK);
}

bool db_join_room(PGconn *conn, int32_t user_id, int32_t room_id) {
    if (!conn || user_id <= 0 || room_id <= 0) return false;

    char user_id_str[32], room_id_str[32];
    snprintf(user_id_str, sizeof(user_id_str), "%d", user_id);
    snprintf(room_id_str, sizeof(room_id_str), "%d", room_id);

    const char* paramValues[2] = { user_id_str, room_id_str };

    PGresult* res = PQexecParams(conn,
        "INSERT INTO user_rooms (user_id, room_id, is_active) VALUES ($1, $2, true) ON CONFLICT (user_id) DO UPDATE SET room_id = $2, is_active = true",
        2, NULL, paramValues, NULL, NULL, 0);

    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK);
    if (!success) {
        LOG_ERROR(user_id, "DB_JOIN_ROOM", "db_join_room failed: %s", PQerrorMessage(conn));
    }
    PQclear(res);
    return success;
}

bool db_leave_room(PGconn *conn, int32_t user_id, int32_t room_id) {
    if (!conn || user_id <= 0 || room_id <= 0) return false;

    char user_id_str[32], room_id_str[32];
    snprintf(user_id_str, sizeof(user_id_str), "%d", user_id);
    snprintf(room_id_str, sizeof(room_id_str), "%d", room_id);

    const char* paramValues[2] = { user_id_str, room_id_str };

    PGresult* res = PQexecParams(conn,
        "UPDATE user_rooms SET is_active = false WHERE user_id = $1 AND room_id = $2",
        2, NULL, paramValues, NULL, NULL, 0);

    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK);
    if (!success) {
        LOG_ERROR(user_id, "DB_LEAVE_ROOM", "db_leave_room failed: %s", PQerrorMessage(conn));
    }
    PQclear(res);
    return success;
}

// === ITEM OPERATIONS ===
int32_t db_create_item(PGconn *conn, int32_t room_id, int32_t seller_id, const char* name, const char* desc,
                       int64_t start_price_vnd, int64_t buy_now_price_vnd, uint32_t duration_sec)
{
    if (!conn || room_id <= 0 || seller_id <= 0 || !name || start_price_vnd < 0) return -1;

    char room_str[32], seller_str[32], start_str[64], buy_now_str[64], dur_str[32];
    snprintf(room_str, sizeof(room_str), "%d", room_id);
    snprintf(seller_str, sizeof(seller_str), "%d", seller_id);
    snprintf(start_str, sizeof(start_str), "%" PRId64, start_price_vnd);
    snprintf(buy_now_str, sizeof(buy_now_str), "%" PRId64, buy_now_price_vnd);
    snprintf(dur_str, sizeof(dur_str), "%u", duration_sec);

    // Get next queue position
    char queue_query[256];
    snprintf(queue_query, sizeof(queue_query),
        "SELECT COALESCE(MAX(queue_position), 0) + 1 FROM auction_items WHERE room_id=%d", room_id);
    PGresult* queue_res = PQexec(conn, queue_query);
    int queue_pos = 0;
    if (PQntuples(queue_res) > 0) {
        queue_pos = atoi(PQgetvalue(queue_res, 0, 0));
    }
    PQclear(queue_res);

    char queue_str[32];
    snprintf(queue_str, sizeof(queue_str), "%d", queue_pos);

    const char* paramValues[10];
    paramValues[0] = name;
    paramValues[1] = desc ? desc : "";
    paramValues[2] = start_str;
    paramValues[3] = start_str;
    paramValues[4] = buy_now_str;
    paramValues[5] = "available";
    paramValues[6] = room_str;
    paramValues[7] = seller_str;
    paramValues[8] = queue_str;
    paramValues[9] = dur_str;

    PGresult* res = PQexecParams(conn,
        "INSERT INTO auction_items (item_name, description, starting_price, current_price, buy_now_price, "
        "status, room_id, created_by, queue_position, auction_duration) "
        "VALUES ($1, $2, $3, $4, $5, $6, $7, $8, $9, $10) RETURNING item_id",
        10, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        LOG_ERROR(seller_id, "DB_CREATE_ITEM", "Create item failed: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    int32_t item_id = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    return item_id;
}

bool db_delete_item(PGconn *conn, int32_t item_id, int32_t user_id)
{
    if (!conn || item_id <= 0 || user_id <= 0) return false;

    char item_id_str[32];
    char user_id_str[32];
    snprintf(item_id_str, sizeof(item_id_str), "%d", item_id);
    snprintf(user_id_str, sizeof(user_id_str), "%d", user_id);
    const char* paramValues[] = { item_id_str, user_id_str };

    PGresult* res = PQexecParams(conn,
        "UPDATE auction_items SET status='cancelled' WHERE item_id=$1 AND created_by=$2",
        2, NULL, paramValues, NULL, NULL, 0);

    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK && atoi(PQcmdTuples(res)) > 0);
    if (!success) {
        LOG_ERROR(user_id, "DB_DELETE_ITEM", "db_delete_item failed: %s", PQerrorMessage(conn));
    }
    PQclear(res);
    return success;
}

bool db_get_item_details(PGconn *conn, int32_t item_id, PGresult** res)
{
    if (!conn || item_id <= 0) return false;

    char query[256];
    snprintf(query, sizeof(query),
        "SELECT item_id, item_name, description, starting_price, current_price, buy_now_price, "
        "status, created_by, room_id FROM auction_items WHERE item_id=%d", item_id);
    *res = PQexec(conn, query);
    return (PQresultStatus(*res) == PGRES_TUPLES_OK && PQntuples(*res) > 0);
}

// === BIDDING OPERATIONS ===

static int64_t parse_decimal_to_int64(const char* decimal_str) {
    char temp_str[64];
    strncpy(temp_str, decimal_str, sizeof(temp_str) - 1);
    temp_str[sizeof(temp_str) - 1] = '\0';

    char* dot = strchr(temp_str, '.');
    if (dot) {
        *dot = '\0';
    }
    return atoll(temp_str);
}

bool db_place_bid(PGconn *conn, int32_t item_id, int32_t bidder_id, int64_t bid_amount_vnd, int64_t* new_current_price_vnd)
{
    if (!conn || item_id <= 0 || bidder_id <= 0 || bid_amount_vnd <= 0) return false;

    int64_t user_balance = 0;
    if (!db_get_user_balance(conn, bidder_id, &user_balance)) {
        LOG_ERROR(bidder_id, "BID_FAILED", "Could not get user balance");
        return false;
    }

    if (user_balance < bid_amount_vnd) {
        LOG_WARN(bidder_id, "BID_REJECTED", "Insufficient balance. User has %ld, needs %ld", user_balance, bid_amount_vnd);
        return false;
    }

    // Start transaction
    PQexec(conn, "BEGIN");

    // Get current price, starting price, and status with lock
    char item_str[32];
    snprintf(item_str, sizeof(item_str), "%d", item_id);
    const char* param[1] = { item_str };

    PGresult* res = PQexecParams(conn,
        "SELECT current_price, starting_price FROM auction_items WHERE item_id=$1 AND status = 'active' FOR UPDATE",
        1, NULL, param, NULL, NULL, 0);

    if (PQntuples(res) == 0) {
        PQclear(res);
        PQexec(conn, "ROLLBACK");
        return false;
    }

    int64_t current_price = parse_decimal_to_int64(PQgetvalue(res, 0, 0));
    int64_t starting_price = parse_decimal_to_int64(PQgetvalue(res, 0, 1));
    PQclear(res);

    // Get bid count for the item
    res = PQexecParams(conn, "SELECT COUNT(*) FROM bids WHERE item_id=$1", 1, NULL, param, NULL, NULL, 0);
    int num_bids = 0;
    if (PQntuples(res) > 0) {
        num_bids = atoi(PQgetvalue(res, 0, 0));
    }
    PQclear(res);

    LOG_INFO(bidder_id, "BID_CHECK", "Bid amount: %ld, current price: %ld, starting price: %ld, num_bids: %d", bid_amount_vnd, current_price, starting_price, num_bids);

    // Check if bid is valid
    if (num_bids == 0) {
        if (bid_amount_vnd < starting_price) {
            LOG_WARN(bidder_id, "BID_REJECTED", "First bid amount %ld is less than starting price %ld", bid_amount_vnd, starting_price);
            PQexec(conn, "ROLLBACK");
            return false;
        }
    } else {
        if (bid_amount_vnd < current_price + 10000) {
            LOG_WARN(bidder_id, "BID_REJECTED", "Subsequent bid amount %ld is not at least 10000 VND higher than current price %ld", bid_amount_vnd, current_price);
            PQexec(conn, "ROLLBACK");
            return false;
        }
    }

    char bidder_str[32], bid_str[64];
    snprintf(bidder_str, sizeof(bidder_str), "%d", bidder_id);
    snprintf(bid_str, sizeof(bid_str), "%" PRId64, bid_amount_vnd);

    // Update item price
    const char* update_params[2] = { bid_str, item_str };
    res = PQexecParams(conn, "UPDATE auction_items SET current_price = $1 WHERE item_id = $2", 2, NULL, update_params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        LOG_ERROR(bidder_id, "DB_BID_FAILED", "db_place_bid (update) failed: %s", PQerrorMessage(conn));
        PQclear(res);
        PQexec(conn, "ROLLBACK");
        return false;
    }
    PQclear(res);

    // Insert new bid
    const char* insert_params[3] = { item_str, bidder_str, bid_str };
    res = PQexecParams(conn, "INSERT INTO bids (item_id, user_id, bid_amount) VALUES ($1, $2, $3)", 3, NULL, insert_params, NULL, NULL, 0);
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        LOG_ERROR(bidder_id, "DB_BID_FAILED", "db_place_bid (insert) failed: %s", PQerrorMessage(conn));
        PQclear(res);
        PQexec(conn, "ROLLBACK");
        return false;
    }
    
    PQclear(res);
    PQexec(conn, "COMMIT");
    *new_current_price_vnd = bid_amount_vnd;
    return true;
}

bool db_buy_now(PGconn *conn, int32_t item_id, int32_t buyer_id, int64_t buy_now_price_vnd)
{
    if (!conn || item_id <= 0 || buyer_id <= 0) return false;

    char item_str[32], buyer_str[32], price_str[64];
    snprintf(item_str, sizeof(item_str), "%d", item_id);
    snprintf(buyer_str, sizeof(buyer_str), "%d", buyer_id);
    snprintf(price_str, sizeof(price_str), "%" PRId64, buy_now_price_vnd);

    const char* params[3] = { buyer_str, price_str, item_str };

    PGresult* res = PQexecParams(conn,
        "UPDATE auction_items SET status='sold', winner_id=$1, final_price=$2 "
        "WHERE item_id=$3 AND status IN ('available', 'active')",
        3, NULL, params, NULL, NULL, 0);

    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK && atoi(PQcmdTuples(res)) > 0);
    PQclear(res);

    if (success) {
        db_update_balance(conn, buyer_id, -buy_now_price_vnd);
    }

    return success;
}

bool db_update_item_winner(PGconn *conn, int32_t item_id, int32_t winner_id, int64_t final_price_vnd)
{
    if (!conn || item_id <= 0 || winner_id <= 0) return false;

    char item_str[32], winner_str[32], price_str[64];
    snprintf(item_str, sizeof(item_str), "%d", item_id);
    snprintf(winner_str, sizeof(winner_str), "%d", winner_id);
    snprintf(price_str, sizeof(price_str), "%" PRId64, final_price_vnd);

    const char* params[3] = { winner_str, price_str, item_str };

    PGresult* res = PQexecParams(conn,
        "UPDATE auction_items SET status='sold', winner_id=$1, final_price=$2 "
        "WHERE item_id=$3",
        3, NULL, params, NULL, NULL, 0);

    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK);
    PQclear(res);
    return success;
}

bool db_get_user_history(PGconn *conn, int32_t user_id, PGresult** res)
{
    if (!conn || user_id <= 0) return false;

    char user_id_str[32];
    snprintf(user_id_str, sizeof(user_id_str), "%d", user_id);
    const char* paramValues[] = { user_id_str };

    const char* query = 
        "SELECT b.bid_time, i.item_name, b.bid_amount "
        "FROM bids b JOIN auction_items i ON b.item_id = i.item_id "
        "WHERE b.user_id = $1 ORDER BY b.bid_time DESC LIMIT 50";
    
    *res = PQexecParams(conn, query, 1, NULL, paramValues, NULL, NULL, 0);

    return (PQresultStatus(*res) == PGRES_TUPLES_OK);
}

bool db_get_room_creator_id(PGconn *conn, int32_t room_id, int32_t *creator_id) {
    if (!conn || room_id <= 0 || !creator_id) return false;

    char room_id_str[32];
    snprintf(room_id_str, sizeof(room_id_str), "%d", room_id);
    const char* paramValues[] = { room_id_str };

    PGresult* res = PQexecParams(conn,
        "SELECT created_by FROM auction_rooms WHERE room_id = $1",
        1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        PQclear(res);
        return false;
    }

    *creator_id = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    return true;
}

// === SEARCH OPERATIONS ===
bool db_search_items(PGconn *conn, const char* search_term, PGresult** res)
{
    if (!conn) return false;

    if (search_term && strlen(search_term) > 0) {
        const char *sql = "SELECT item_id, item_name, description, starting_price, current_price, "
                          "buy_now_price, status, room_id FROM auction_items "
                          "WHERE (item_name ILIKE $1 OR description ILIKE $1) "
                          "ORDER BY item_id DESC";
        char param_val[258]; 
        snprintf(param_val, sizeof(param_val), "%%%s%%", search_term);
        const char *paramValues[1] = {param_val};
        *res = PQexecParams(conn, sql, 1, NULL, paramValues, NULL, NULL, 0);
    } else {
        const char *sql = "SELECT item_id, item_name, description, starting_price, current_price, "
                          "buy_now_price, status, room_id FROM auction_items "
                          "ORDER BY item_id DESC";
        *res = PQexec(conn, sql);
    }
    return (PQresultStatus(*res) == PGRES_TUPLES_OK);
}

bool db_search_items_by_time(PGconn *conn, const char* start_time, const char* end_time, PGresult** res)
{
    if (!conn) return false;

    const char *sql = "SELECT item_id, item_name, description, starting_price, current_price, "
                      "buy_now_price, status, room_id FROM auction_items "
                      "WHERE created_at BETWEEN $1 AND $2 "
                      "ORDER BY created_at DESC";
    const char *paramValues[2] = {start_time, end_time};
    *res = PQexecParams(conn, sql, 2, NULL, paramValues, NULL, NULL, 0);
    
    return (PQresultStatus(*res) == PGRES_TUPLES_OK);
}

bool db_get_highest_bidder(PGconn *conn, int32_t item_id, int32_t *winner_id, int64_t *final_price) {
    if (!conn || item_id <= 0 || !winner_id || !final_price) return false;

    char item_id_str[32];
    snprintf(item_id_str, sizeof(item_id_str), "%d", item_id);
    const char* paramValues[] = { item_id_str };

    PGresult* res = PQexecParams(conn,
        "SELECT user_id, bid_amount FROM bids WHERE item_id = $1 ORDER BY bid_amount DESC, bid_time ASC LIMIT 1",
        1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        *winner_id = -1;
        *final_price = 0;
        PQclear(res);
        return false; // No bids
    }

    *winner_id = atoi(PQgetvalue(res, 0, 0));
    *final_price = atoll(PQgetvalue(res, 0, 1));

    PQclear(res);
    return true;
}

bool db_update_item_status(PGconn *conn, int32_t item_id, const char *status) {
    if (!conn || item_id <= 0 || !status) return false;

    char item_id_str[32];
    snprintf(item_id_str, sizeof(item_id_str), "%d", item_id);
    const char* paramValues[] = { status, item_id_str };

    PGresult* res = PQexecParams(conn,
        "UPDATE auction_items SET status = $1 WHERE item_id = $2",
        2, NULL, paramValues, NULL, NULL, 0);

    bool success = (PQresultStatus(res) == PGRES_COMMAND_OK);
    PQclear(res);
    return success;
}

bool db_get_next_available_item(PGconn *conn, int32_t room_id, int32_t *item_id, uint32_t *duration_sec) {
    if (!conn || room_id <= 0 || !item_id || !duration_sec) return false;

    LOG_INFO(-1, "DB_GET_ITEM", "Getting next available item for room %d", room_id);

    char room_id_str[32];
    snprintf(room_id_str, sizeof(room_id_str), "%d", room_id);
    const char* paramValues[] = { room_id_str };

    PGresult* res = PQexecParams(conn,
        "SELECT item_id, auction_duration FROM auction_items WHERE room_id = $1 AND status = 'available' ORDER BY queue_position ASC LIMIT 1",
        1, NULL, paramValues, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK || PQntuples(res) == 0) {
        LOG_INFO(-1, "DB_GET_ITEM", "Found 0 items");
        PQclear(res);
        return false;
    }

    LOG_INFO(-1, "DB_GET_ITEM", "Found %d items", PQntuples(res));
    *item_id = atoi(PQgetvalue(res, 0, 0));
    *duration_sec = atoi(PQgetvalue(res, 0, 1));

    PQclear(res);
    return true;
}

bool db_get_item_info(PGconn *conn, int32_t item_id, PGresult** res)
{
    if (!conn || item_id <= 0) return false;

    char item_id_str[32];
    snprintf(item_id_str, sizeof(item_id_str), "%d", item_id);
    const char* paramValues[] = { item_id_str };

    const char* query =
        "SELECT item_id, item_name, description, starting_price, current_price, buy_now_price, "
        "status, created_by, room_id FROM auction_items WHERE item_id=$1";
    
    *res = PQexecParams(conn, query, 1, NULL, paramValues, NULL, NULL, 0);
    return (PQresultStatus(*res) == PGRES_TUPLES_OK);
}
