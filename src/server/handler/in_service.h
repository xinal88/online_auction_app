#ifndef IN_SERVICE_H
#define IN_SERVICE_H

#include <stdint.h>
#include "client_manager.h"

void handle_view_items(client_context_t *cli_ctx, uint32_t request_id);
void handle_create_item(client_context_t *cli_ctx, uint32_t request_id);
void handle_delete_item(client_context_t *cli_ctx, uint32_t request_id);
void handle_bid(client_context_t *cli_ctx, uint32_t request_id);
void handle_buy_now(client_context_t *cli_ctx, uint32_t request_id);
void handle_chat(client_context_t *cli_ctx, uint32_t request_id);
void handle_start_auction(client_context_t *cli_ctx, uint32_t request_id);

#endif // IN_SERVICE_H
