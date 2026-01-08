#ifndef OUT_SERVICE_H
#define OUT_SERVICE_H

#include <stdint.h>
#include <stdbool.h>
#include "client_manager.h"

void handle_create_auction_room(client_context_t *cli_ctx, uint32_t request_id);
void handle_list_auction_rooms(client_context_t *cli_ctx, uint32_t request_id);
void handle_search_rooms_by_name(client_context_t *cli_ctx, uint32_t request_id);
void handle_search_item(client_context_t *cli_ctx, uint32_t request_id);
void handle_search_item_by_time(client_context_t *cli_ctx, uint32_t request_id);
void handle_join_auction_room(client_context_t *cli_ctx, uint32_t request_id);
void handle_leave_auction_room(client_context_t *cli_ctx, uint32_t request_id);
bool start_next_auction_in_room(uint32_t room_id);

#endif // OUT_SERVICE_H
