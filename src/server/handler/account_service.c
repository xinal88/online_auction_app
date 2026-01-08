#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include "account_service.h"
#include "protocol.h"
#include "protocol_payloads.h"
#include "db_adapter.h"
#include "client_manager.h" 
#include "utils.h"
#include "network_utils.h"

void handle_deposit(client_context_t *cli_ctx, uint32_t request_id){
    MoneyReq payload;
    MoneyRes res_payload;
    memset(&res_payload, 0, sizeof(MoneyRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(MoneyReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive deposit payload or client disconnected.");
        return;
    }

    uint32_t user_id = payload.user_id;
    // Optionally: if (user_id != cli_ctx->user_id) handle error

    if (db_update_balance(cli_ctx->db_conn, user_id, payload.amount)) {
        res_payload.status = 0;
        int64_t new_balance;
        if (db_get_user_balance(cli_ctx->db_conn, user_id, &new_balance)) {
            res_payload.new_balance = new_balance;
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Deposit failed", sizeof(res_payload.message) - 1);
        res_payload.new_balance = 0; // Or current balance if possible
    }
    send_response(cli_ctx->sockfd, DEPOSIT_RES, request_id, &res_payload, sizeof(MoneyRes));
}

void handle_redeem(client_context_t *cli_ctx, uint32_t request_id){
    MoneyReq payload;
    MoneyRes res_payload;
    memset(&res_payload, 0, sizeof(MoneyRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(MoneyReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive redeem payload or client disconnected.");
        return;
    }

    uint32_t user_id = payload.user_id;
    // Optionally: if (user_id != cli_ctx->user_id) handle error

    // Redeem is essentially a negative deposit
    if (db_update_balance(cli_ctx->db_conn, user_id, -payload.amount)) {
        res_payload.status = 0;
        strncpy(res_payload.message, "Redeem successful", sizeof(res_payload.message) - 1);
                int64_t new_balance;
        if (db_get_user_balance(cli_ctx->db_conn, user_id, &new_balance)) {
            res_payload.new_balance = new_balance;
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Redeem failed. Insufficient balance or invalid amount.", sizeof(res_payload.message) - 1);
        res_payload.new_balance = 0; // Or current balance if possible
    }
    send_response(cli_ctx->sockfd, REDEEM_RES, request_id, &res_payload, sizeof(MoneyRes));
}

void handle_view_history(client_context_t *cli_ctx, uint32_t request_id){
    ViewHistoryReq payload; 
    ViewHistoryRes res_payload;
    memset(&res_payload, 0, sizeof(ViewHistoryRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(ViewHistoryReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive view history payload or client disconnected.");
        return;
    }

    // Ensure the request is for the user who is actually logged in
    if (payload.user_id != cli_ctx->user_id) {
        res_payload.status = 1; // Error
        strncpy(res_payload.message, "Unauthorized to view this user's history.", sizeof(res_payload.message) - 1);
        res_payload.count = 0;
        send_response(cli_ctx->sockfd, VIEW_HISTORY_RES, request_id, &res_payload, sizeof(ViewHistoryRes));
        return;
    }

    PGresult* res = NULL;
    if (db_get_user_history(cli_ctx->db_conn, cli_ctx->user_id, &res)) {
        int num_items = PQntuples(res);
        res_payload.status = 0;
        strncpy(res_payload.message, "History retrieved successfully", sizeof(res_payload.message) - 1);
        res_payload.count = num_items;
        
        // 1. Send the initial response with the count
        send_response(cli_ctx->sockfd, VIEW_HISTORY_RES, request_id, &res_payload, sizeof(ViewHistoryRes));

        // 2. If there are items, send each one as a separate notification
        if (num_items > 0) {
            for (int i = 0; i < num_items; i++) {
                BidHistoryInfo item_payload;
                memset(&item_payload, 0, sizeof(BidHistoryInfo));

                // Populate the payload from the database result
                strncpy(item_payload.bid_time, PQgetvalue(res, i, 0), sizeof(item_payload.bid_time) - 1);
                strncpy(item_payload.item_name, PQgetvalue(res, i, 1), sizeof(item_payload.item_name) - 1);
                item_payload.bid_amount = atoll(PQgetvalue(res, i, 2));
                
                // Manually create and send the notification message for each item
                MessageHeader item_header;
                item_header.type = BID_HISTORY_ITEM_NOTIFY;
                item_header.request_id = request_id; // Keep same request_id for context
                item_header.payload_length = sizeof(BidHistoryInfo);
                
                if (send_all(cli_ctx->sockfd, &item_header, sizeof(MessageHeader)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_HISTORY", "Failed to send history item header: %s", strerror(errno));
                    break; 
                }
                if (send_all(cli_ctx->sockfd, &item_payload, sizeof(BidHistoryInfo)) <= 0) {
                    LOG_ERROR(cli_ctx->user_id, "SEND_HISTORY", "Failed to send history item payload: %s", strerror(errno));
                    break;
                }
            }
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to retrieve history from database", sizeof(res_payload.message) - 1);
        res_payload.count = 0;
        send_response(cli_ctx->sockfd, VIEW_HISTORY_RES, request_id, &res_payload, sizeof(ViewHistoryRes));
    }
    
    if (res) PQclear(res);
}

void handle_get_user_info(client_context_t *cli_ctx, uint32_t request_id){
    GetUserInfoReq payload;
    GetUserInfoRes res_payload;
    memset(&res_payload, 0, sizeof(GetUserInfoRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(GetUserInfoReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive get user info payload or client disconnected.");
        return;
    }

    uint32_t user_id = payload.user_id;
    // Optionally: if (user_id != cli_ctx->user_id) handle error

        int64_t balance;
    if (db_get_user_info(cli_ctx->db_conn, user_id, res_payload.username, res_payload.email, 
                         res_payload.bank_account, res_payload.bank_name, &balance)) {
        res_payload.balance = balance;
        res_payload.status = 0;
        strncpy(res_payload.message, "User info retrieved successfully", sizeof(res_payload.message) - 1);
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to retrieve user info", sizeof(res_payload.message) - 1);
    }
    send_response(cli_ctx->sockfd, GET_USER_INFO_RES, request_id, &res_payload, sizeof(GetUserInfoRes));
}

void handle_update_user_info(client_context_t *cli_ctx, uint32_t request_id){
    UpdateUserInfoReq payload;
    UpdateUserInfoRes res_payload;
    memset(&res_payload, 0, sizeof(UpdateUserInfoRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(UpdateUserInfoReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive update user info payload or client disconnected.");
        return;
    }

    uint32_t user_id = payload.user_id;
    // Optionally: if (user_id != cli_ctx->user_id) handle error

    if (db_update_user_info(cli_ctx->db_conn, user_id, payload.email, payload.bank_account, payload.bank_name)) {
        res_payload.status = 0;
        strncpy(res_payload.message, "User info updated successfully", sizeof(res_payload.message) - 1);
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to update user info", sizeof(res_payload.message) - 1);
    }
    send_response(cli_ctx->sockfd, UPDATE_USER_INFO_RES, request_id, &res_payload, sizeof(UpdateUserInfoRes));
}
