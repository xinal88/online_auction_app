#include <stdio.h>
#include <string.h>
#include <stdlib.h> // For atoi
#include <unistd.h>
#include <errno.h>
#include "in_service.h"
#include "protocol.h"
#include "protocol_payloads.h"
#include "db_adapter.h"
#include "client_manager.h" 
#include "utils.h"
#include "network_utils.h"
#include "auction_timer.h"

void handle_view_items(client_context_t *cli_ctx, uint32_t request_id) {
    ViewItemsReq payload;
    ViewItemsRes res_payload;
    memset(&res_payload, 0, sizeof(ViewItemsRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(ViewItemsReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive view items payload or client disconnected.");
        return;
    }

    PGresult* res = NULL;
    if (db_get_room_items(cli_ctx->db_conn, payload.room_id, &res)) {
        int num_items = PQntuples(res);
        res_payload.status = 0;
        strncpy(res_payload.message, "Items retrieved successfully", sizeof(res_payload.message) - 1);
        res_payload.count = num_items;
        
        // 1. Send the initial response with the count
        send_response(cli_ctx->sockfd, VIEW_ITEMS_RES, request_id, &res_payload, sizeof(ViewItemsRes));

        // 2. If there are items, send each one as a separate notification
        if (num_items > 0) {
            for (int i = 0; i < num_items; i++) {
                ItemInfo item_payload;
                memset(&item_payload, 0, sizeof(ItemInfo));

                // Populate the payload from the database result
                item_payload.item_id = atoi(PQgetvalue(res, i, 0));
                strncpy(item_payload.item_name, PQgetvalue(res, i, 1), sizeof(item_payload.item_name) - 1);
                strncpy(item_payload.description, PQgetvalue(res, i, 2), sizeof(item_payload.description) - 1);
                // Skip starting_price (index 3) - ItemInfo doesn't have this field
                item_payload.current_price = atoll(PQgetvalue(res, i, 4));
                item_payload.buy_now_price = atoll(PQgetvalue(res, i, 5));
                strncpy(item_payload.status, PQgetvalue(res, i, 6), sizeof(item_payload.status) - 1);
                item_payload.room_id = payload.room_id;
                item_payload.remaining_sec = auction_timer_get_remaining_sec(item_payload.item_id);
                item_payload.image_url[0] = '\0'; // Empty image URL for now
                
                // Manually create and send the notification message for each item
                MessageHeader item_header;
                item_header.type = ITEM_INFO_NOTIFY;
                item_header.request_id = request_id; // Keep same request_id for context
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
        strncpy(res_payload.message, "Failed to retrieve items", sizeof(res_payload.message) - 1);
        res_payload.count = 0;
        send_response(cli_ctx->sockfd, VIEW_ITEMS_RES, request_id, &res_payload, sizeof(ViewItemsRes));
    }
    if (res) PQclear(res);
}

void handle_create_item(client_context_t *cli_ctx, uint32_t request_id) {
    CreateItemReq payload;
    CreateItemRes res_payload;
    memset(&res_payload, 0, sizeof(CreateItemRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(CreateItemReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive create item payload or client disconnected.");
        return;
    }

    // `user_id` from payload is the `seller_id` for the item.
    int32_t item_id = db_create_item(
        cli_ctx->db_conn,
        payload.room_id,
        cli_ctx->user_id, // Use cli_ctx->user_id
        payload.name,
        payload.description,
        payload.start_price,
        payload.buy_now_price,
        payload.duration_sec
    );

    if (item_id > 0) {
        res_payload.status = 0;
        strncpy(res_payload.message, "Item created successfully", sizeof(res_payload.message) - 1);
        res_payload.item_id = item_id;
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to create item", sizeof(res_payload.message) - 1);
        res_payload.item_id = 0;
    }
    send_response(cli_ctx->sockfd, CREATE_ITEM_RES, request_id, &res_payload, sizeof(CreateItemRes));
}

void handle_delete_item(client_context_t *cli_ctx, uint32_t request_id) {
    DeleteItemReq payload;
    DeleteItemRes res_payload;
    memset(&res_payload, 0, sizeof(DeleteItemRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(DeleteItemReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive delete item payload or client disconnected.");
        return;
    }

    // Verify user is authorized to delete this item (is the creator)
    if (db_delete_item(cli_ctx->db_conn, payload.item_id, cli_ctx->user_id)) {
        res_payload.status = 0;
        strncpy(res_payload.message, "Item cancelled successfully", sizeof(res_payload.message) - 1);
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to delete item. You may not be the creator or the item does not exist.", sizeof(res_payload.message) - 1);
    }
    send_response(cli_ctx->sockfd, DELETE_ITEM_RES, request_id, &res_payload, sizeof(DeleteItemRes));
}

void handle_bid(client_context_t *cli_ctx, uint32_t request_id) {
    BidReq payload;
    BidRes res_payload;
    memset(&res_payload, 0, sizeof(BidRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(BidReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive bid payload or client disconnected.");
        return;
    }

    // Get item details to check buy_now_price and status
    PGresult* item_details_res = NULL;
    int64_t buy_now_price = 0;
    char item_status[50];
    bool is_buy_now = false;

    if (db_get_item_details(cli_ctx->db_conn, payload.item_id, &item_details_res)) {
        if (PQntuples(item_details_res) > 0) {
            // Check if buy_now_price is set and if bid amount triggers it
            if (!PQgetisnull(item_details_res, 0, 5)) {
                buy_now_price = atoll(PQgetvalue(item_details_res, 0, 5));
                if (buy_now_price > 0 && payload.bid_amount >= buy_now_price) {
                    is_buy_now = true;
                }
            }
            strncpy(item_status, PQgetvalue(item_details_res, 0, 6), sizeof(item_status) - 1);
            item_status[sizeof(item_status) - 1] = '\0';
        }
        PQclear(item_details_res);
    }

    // If bid is a buy now
    if (is_buy_now) {
        if (strcmp(item_status, "active") != 0 && strcmp(item_status, "available") != 0) {
            res_payload.status = 1;
            strncpy(res_payload.message, "Item is no longer available for purchase.", sizeof(res_payload.message) - 1);
            send_response(cli_ctx->sockfd, BID_RES, request_id, &res_payload, sizeof(BidRes));
            return;
        }

        if (db_buy_now(cli_ctx->db_conn, payload.item_id, cli_ctx->user_id, buy_now_price)) {
            res_payload.status = 0;
            strncpy(res_payload.message, "Your bid was high enough to buy the item now!", sizeof(res_payload.message) - 1);
            send_response(cli_ctx->sockfd, BID_RES, request_id, &res_payload, sizeof(BidRes)); // Send success to the bidder

            auction_timer_stop(payload.item_id);

            // Broadcast ItemSold notify
            ItemSold item_sold_payload;
            memset(&item_sold_payload, 0, sizeof(ItemSold));
            item_sold_payload.item_id = payload.item_id;
            item_sold_payload.winner_id = cli_ctx->user_id;
            db_get_username_by_id(cli_ctx->db_conn, cli_ctx->user_id, item_sold_payload.winner_name, sizeof(item_sold_payload.winner_name));
            item_sold_payload.final_price = buy_now_price;

            if (cli_ctx->room_id != -1) {
                broadcast_to_room(cli_ctx->room_id, ITEM_SOLD, &item_sold_payload, sizeof(ItemSold));
                sleep(5); // Give clients time to see the message
                start_next_auction_in_room(cli_ctx->room_id);
            }
        } else {
            res_payload.status = 1;
            strncpy(res_payload.message, "Buy now failed. Not enough balance or item unavailable.", sizeof(res_payload.message) - 1);
            send_response(cli_ctx->sockfd, BID_RES, request_id, &res_payload, sizeof(BidRes));
        }
        return; // Important: stop processing here
    }


    // --- Normal Bid Logic ---
    int64_t new_current_price = 0;
    if (db_place_bid(cli_ctx->db_conn, payload.item_id, cli_ctx->user_id, payload.bid_amount, &new_current_price)) { // Use cli_ctx->user_id
        res_payload.status = 0;
        strncpy(res_payload.message, "Bid placed successfully", sizeof(res_payload.message) - 1);

        // Anti-sniping: reset timer if bid is in the last 30s
        if (auction_timer_get_remaining_sec(payload.item_id) <= 30) {
            auction_timer_reset(payload.item_id, 30);
        }

        // Broadcast BidNotify to all clients in the room
        BidNotify bid_notify_payload;
        memset(&bid_notify_payload, 0, sizeof(BidNotify));
        bid_notify_payload.item_id = payload.item_id;
        bid_notify_payload.new_price = new_current_price;
        bid_notify_payload.winner_id = cli_ctx->user_id; // Current bidder is the leading bidder
        db_get_username_by_id(cli_ctx->db_conn, cli_ctx->user_id, bid_notify_payload.winner_name, sizeof(bid_notify_payload.winner_name));

        if (cli_ctx->room_id != -1) {
            broadcast_to_room(cli_ctx->room_id, BID_NOTIFY, &bid_notify_payload, sizeof(BidNotify));
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Bid failed. Amount too low or item not available.", sizeof(res_payload.message) - 1);
    }
    send_response(cli_ctx->sockfd, BID_RES, request_id, &res_payload, sizeof(BidRes));
}

void handle_buy_now(client_context_t *cli_ctx, uint32_t request_id) {
    BuyNowReq payload;
    BuyNowRes res_payload;
    memset(&res_payload, 0, sizeof(BuyNowRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(BuyNowReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive buy now payload or client disconnected.");
        return;
    }

    // Need to get the buy_now_price from the database for the item
    PGresult* item_details_res = NULL;
    int64_t buy_now_price = 0;
    if (db_get_item_details(cli_ctx->db_conn, payload.item_id, &item_details_res)) {
        buy_now_price = atoll(PQgetvalue(item_details_res, 0, 5));
        PQclear(item_details_res);
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Failed to get item details for buy now.", sizeof(res_payload.message) - 1);
        send_response(cli_ctx->sockfd, BUY_NOW_RES, request_id, &res_payload, sizeof(BuyNowRes));
        return;
    }

    if (db_buy_now(cli_ctx->db_conn, payload.item_id, cli_ctx->user_id, buy_now_price)) { // Use cli_ctx->user_id
        res_payload.status = 0;
        strncpy(res_payload.message, "Item bought successfully", sizeof(res_payload.message) - 1);
        
        auction_timer_stop(payload.item_id);

        // Broadcast ItemSold notify to all clients in the room
        ItemSold item_sold_payload;
        memset(&item_sold_payload, 0, sizeof(ItemSold));
        item_sold_payload.item_id = payload.item_id;
        item_sold_payload.winner_id = cli_ctx->user_id;
        db_get_username_by_id(cli_ctx->db_conn, cli_ctx->user_id, item_sold_payload.winner_name, sizeof(item_sold_payload.winner_name));
        item_sold_payload.final_price = buy_now_price; // Or current_price if different

        if (cli_ctx->room_id != -1) {
            broadcast_to_room(cli_ctx->room_id, ITEM_SOLD, &item_sold_payload, sizeof(ItemSold));
            sleep(5);
            start_next_auction_in_room(cli_ctx->room_id);
        }
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "Buy now failed. Item might be sold or unavailable.", sizeof(res_payload.message) - 1);
    }
    send_response(cli_ctx->sockfd, BUY_NOW_RES, request_id, &res_payload, sizeof(BuyNowRes));
}

void handle_chat(client_context_t *cli_ctx, uint32_t request_id) {
    ChatReq payload;
    ChatNotify chat_notify_payload;
    memset(&chat_notify_payload, 0, sizeof(ChatNotify));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(ChatReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive chat payload or client disconnected.");
        return;
    }

    // Get sender's username
    char sender_name[50];
    if (db_get_username_by_id(cli_ctx->db_conn, cli_ctx->user_id, sender_name, sizeof(sender_name))) {
        chat_notify_payload.sender_id = cli_ctx->user_id;
        strncpy(chat_notify_payload.sender_name, sender_name, sizeof(chat_notify_payload.sender_name) - 1);
        strncpy(chat_notify_payload.text, payload.text, sizeof(chat_notify_payload.text) - 1);

        // Broadcast the chat message to all clients in the room
        if (cli_ctx->room_id != -1) { // Only broadcast if client is in a room
            broadcast_to_room(cli_ctx->room_id, CHAT_NOTIFY, &chat_notify_payload, sizeof(ChatNotify));
        } else {
            // If not in a room, send a private message back to the sender
            // or just print an error. For simplicity, we'll just print.
            LOG_WARN(cli_ctx->user_id, "CHAT_ATTEMPT", "Client %d (User: %d) tried to chat but is not in a room.", cli_ctx->sockfd, cli_ctx->user_id);
        }
    } else {
        LOG_ERROR(cli_ctx->user_id, "CHAT_ERROR", "Failed to get username for client %d (User: %d) for chat message.", cli_ctx->sockfd, cli_ctx->user_id);
    }
    // No response is typically sent for chat requests, as it's a broadcast.
    // However, if there was an error in processing the chat, a negative response
        // could be sent back to the sender.
        }
            
#include "auction_timer.h"

void handle_start_auction(client_context_t *cli_ctx, uint32_t request_id) {
    StartAuctionReq payload;
    StartAuctionRes res_payload;
    memset(&res_payload, 0, sizeof(StartAuctionRes));

    if (recv_all(cli_ctx->sockfd, &payload, sizeof(StartAuctionReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive start auction payload or client disconnected.");
        return;
    }

    int32_t creator_id = -1;
    db_get_room_creator_id(cli_ctx->db_conn, payload.room_id, &creator_id);

    if (creator_id != cli_ctx->user_id) {
        res_payload.status = 1;
        strncpy(res_payload.message, "Only the room creator can start the auction.", sizeof(res_payload.message) - 1);
        send_response(cli_ctx->sockfd, START_AUCTION_RES, request_id, &res_payload, sizeof(StartAuctionRes));
        return;
    }

    if (start_next_auction_in_room(payload.room_id)) {
        res_payload.status = 0;
        strncpy(res_payload.message, "Auction started successfully.", sizeof(res_payload.message) - 1);
    } else {
        res_payload.status = 1;
        strncpy(res_payload.message, "No available items to auction.", sizeof(res_payload.message) - 1);
    }
    send_response(cli_ctx->sockfd, START_AUCTION_RES, request_id, &res_payload, sizeof(StartAuctionRes));
}
