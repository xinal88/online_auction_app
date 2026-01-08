#ifndef AUTH_SERVICE_H
#define AUTH_SERVICE_H

#include <stdint.h>
#include "client_manager.h" // Include client_manager.h for client_context_t

void handle_login(client_context_t *cli_ctx, uint32_t request_id);
void handle_register(client_context_t *cli_ctx, uint32_t request_id);

#endif // AUTH_SERVICE_H
