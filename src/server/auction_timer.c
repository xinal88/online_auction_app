#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include "auction_timer.h"
#include "client_manager.h"
#include "protocol.h"
#include "protocol_payloads.h"
#include "db_adapter.h"
#include "handler/out_service.h"
#include "utils.h"

typedef struct timer_node {
    uint32_t room_id;
    uint32_t item_id;
    uint32_t remaining_sec;
    struct timer_node *next;
} timer_node_t;

static timer_node_t *g_active_timers = NULL;
static pthread_mutex_t g_timers_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_t g_timer_thread;
static PGconn *g_db_conn = NULL;

typedef struct {
    uint32_t room_id;
} next_auction_args;

void *start_next_auction_thread(void *arg) {
    next_auction_args *args = (next_auction_args *)arg;
    uint32_t room_id = args->room_id;
    free(args);

    sleep(1);
    start_next_auction_in_room(room_id);
    return NULL;
}
void *timer_thread_func(void *arg) {
    while (1) {
        sleep(1);
        pthread_mutex_lock(&g_timers_mutex);

        timer_node_t *current = g_active_timers;
        timer_node_t *prev = NULL;

        while (current) {
            current->remaining_sec--;

            if (current->remaining_sec == 30) {
                TimerUpdate notify;
                notify.item_id = current->item_id;
                notify.remaining_sec = 30;
                broadcast_to_room(current->room_id, TIMER_UPDATE, &notify, sizeof(TimerUpdate));
            }

            if (current->remaining_sec <= 0) {
                // Auction ended
                LOG_INFO(-1, "AUCTION_END", "Auction for item %d in room %d has ended.", current->item_id, current->room_id);
                
                int32_t winner_id = -1;
                int64_t final_price = 0;
                db_get_highest_bidder(g_db_conn, current->item_id, &winner_id, &final_price);

                if (winner_id != -1) {
                    db_update_item_status(g_db_conn, current->item_id, "sold");
                    db_update_balance(g_db_conn, winner_id, -final_price);

                    ItemSold notify;
                    notify.item_id = current->item_id;
                    notify.winner_id = winner_id;
                    notify.final_price = final_price;
                    db_get_username_by_id(g_db_conn, winner_id, notify.winner_name, sizeof(notify.winner_name));
                    broadcast_to_room(current->room_id, ITEM_SOLD, &notify, sizeof(ItemSold));
                } else {
                    db_update_item_status(g_db_conn, current->item_id, "expired");
                    ItemSold notify;
                    notify.item_id = current->item_id;
                    notify.winner_id = 0; // 0 indicates expired
                    notify.final_price = 0;
                    notify.winner_name[0] = '\0';
                    broadcast_to_room(current->room_id, ITEM_SOLD, &notify, sizeof(ItemSold));
                }

                // Save room ID for starting the next auction
                uint32_t room_id_to_start_next = current->room_id;

                // Remove timer
                if (prev) {
                    prev->next = current->next;
                } else {
                    g_active_timers = current->next;
                }
                timer_node_t *to_free = current;
                current = current->next;
                free(to_free);

                // Start next auction in a new thread to avoid blocking
                pthread_t next_auction_thread_id;
                next_auction_args *args = malloc(sizeof(next_auction_args));
                args->room_id = room_id_to_start_next;
                if (pthread_create(&next_auction_thread_id, NULL, start_next_auction_thread, args) != 0) {
                    LOG_ERROR(-1, "THREAD_CREATION", "Failed to create next auction thread: %s", strerror(errno));
                    free(args);
                }
                pthread_detach(next_auction_thread_id);

            } else {
                prev = current;
                current = current->next;
            }
        }
        pthread_mutex_unlock(&g_timers_mutex);
    }
    return NULL;
}


void auction_timer_init(PGconn *db_conn) {
    g_db_conn = db_conn;
    if (pthread_create(&g_timer_thread, NULL, timer_thread_func, NULL) != 0) {
        LOG_ERROR(-1, "THREAD_CREATION", "Failed to create timer thread: %s", strerror(errno));
        exit(EXIT_FAILURE);
    }
    pthread_detach(g_timer_thread);
}

void auction_timer_add(uint32_t room_id, uint32_t item_id, uint32_t duration_sec) {
    timer_node_t *new_timer = (timer_node_t *)malloc(sizeof(timer_node_t));
    if (!new_timer) {
        LOG_ERROR(-1, "MEMORY_ALLOCATION", "Failed to allocate memory for new timer: %s", strerror(errno));
        return;
    }
    new_timer->room_id = room_id;
    new_timer->item_id = item_id;
    new_timer->remaining_sec = duration_sec;
    new_timer->next = NULL;

    pthread_mutex_lock(&g_timers_mutex);
    new_timer->next = g_active_timers;
    g_active_timers = new_timer;
    pthread_mutex_unlock(&g_timers_mutex);

    db_update_item_status(g_db_conn, item_id, "active");
    
    PGresult *res = NULL;
    if (db_get_item_info(g_db_conn, item_id, &res)) {
        if (PQntuples(res) > 0) {
            ItemInfo item_info;
            item_info.item_id = atoi(PQgetvalue(res, 0, 0));
            strncpy(item_info.item_name, PQgetvalue(res, 0, 1), sizeof(item_info.item_name) - 1);
            strncpy(item_info.description, PQgetvalue(res, 0, 2), sizeof(item_info.description) - 1);
            item_info.current_price = atoll(PQgetvalue(res, 0, 4));
            item_info.buy_now_price = atoll(PQgetvalue(res, 0, 5));
            strncpy(item_info.status, PQgetvalue(res, 0, 6), sizeof(item_info.status) - 1);
            broadcast_to_room(room_id, ITEM_INFO_NOTIFY, &item_info, sizeof(ItemInfo));
        }
        PQclear(res);
    }
}

void auction_timer_reset(uint32_t item_id, uint32_t new_duration_sec) {
    pthread_mutex_lock(&g_timers_mutex);
    timer_node_t *current = g_active_timers;
    while (current) {
        if (current->item_id == item_id) {
            current->remaining_sec = new_duration_sec;
            
            TimerUpdate notify;
            notify.item_id = current->item_id;
            notify.remaining_sec = new_duration_sec;
            broadcast_to_room(current->room_id, TIMER_UPDATE, &notify, sizeof(TimerUpdate));
            
            break;
        }
        current = current->next;
    }
    pthread_mutex_unlock(&g_timers_mutex);
}

void auction_timer_stop(uint32_t item_id) {
    pthread_mutex_lock(&g_timers_mutex);
    timer_node_t *current = g_active_timers;
    timer_node_t *prev = NULL;
    while (current) {
        if (current->item_id == item_id) {
            if (prev) {
                prev->next = current->next;
            } else {
                g_active_timers = current->next;
            }
            free(current);
            break;
        }
        prev = current;
        current = current->next;
    }
    pthread_mutex_unlock(&g_timers_mutex);
}

uint32_t auction_timer_get_remaining_sec(uint32_t item_id) {
    uint32_t remaining_sec = 0;
    pthread_mutex_lock(&g_timers_mutex);
    timer_node_t *current = g_active_timers;
    while (current) {
        if (current->item_id == item_id) {
            remaining_sec = current->remaining_sec;
            break;
        }
        current = current->next;
    }
    pthread_mutex_unlock(&g_timers_mutex);
    return remaining_sec;
}

bool start_next_auction_in_room(uint32_t room_id) {
    int32_t item_id = -1;
    uint32_t duration_sec = 0;

    if (db_get_next_available_item(g_db_conn, room_id, &item_id, &duration_sec)) {
        AuctionFinishedNotify notify;
        notify.has_more_items = true;
        broadcast_to_room(room_id, AUCTION_FINISHED_NOTIFY, &notify, sizeof(notify));
        sleep(10);
        auction_timer_add(room_id, item_id, duration_sec);
        return true;
    } else {
        LOG_INFO(-1, "AUCTION_END", "No more available items to auction in room %d.", room_id);
        AuctionFinishedNotify notify;
        notify.has_more_items = false;
        broadcast_to_room(room_id, AUCTION_FINISHED_NOTIFY, &notify, sizeof(notify));
        return false;
    }
}
