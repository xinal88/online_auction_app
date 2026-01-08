#ifndef ACCOUNT_SERVICE_H
#define ACCOUNT_SERVICE_H

#include <stdint.h>
#include "client_manager.h"

void handle_deposit(client_context_t *cli_ctx, uint32_t request_id);
void handle_redeem(client_context_t *cli_ctx, uint32_t request_id);
void handle_view_history(client_context_t *cli_ctx, uint32_t request_id);
void handle_get_user_info(client_context_t *cli_ctx, uint32_t request_id);
void handle_update_user_info(client_context_t *cli_ctx, uint32_t request_id);

#endif // ACCOUNT_SERVICE_H
