#ifndef AUCTION_TIMER_H
#define AUCTION_TIMER_H

#include <stdbool.h>
#include <stdint.h>
#include "db_adapter.h"

void auction_timer_init(PGconn *db_conn);
void auction_timer_add(uint32_t room_id, uint32_t item_id, uint32_t duration_sec);
void auction_timer_reset(uint32_t item_id, uint32_t new_duration_sec);
void auction_timer_stop(uint32_t item_id);
uint32_t auction_timer_get_remaining_sec(uint32_t item_id);
bool start_next_auction_in_room(uint32_t room_id);

#endif
