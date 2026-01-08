#include <string.h>
#include <errno.h>
#include "auth_service.h"
#include "client_manager.h" 
#include "protocol.h"
#include "protocol_payloads.h"
#include "db_adapter.h" 
#include "network_utils.h"
#include "utils.h"



void handle_login(client_context_t *cli_ctx, uint32_t request_id) {
    LoginReq payload;
    LoginRes res_payload;
    memset(&res_payload, 0, sizeof(LoginRes));

    // 1. Read the login request payload from the client
    if (recv_all(cli_ctx->sockfd, &payload, sizeof(LoginReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive login payload or client disconnected.");
        return;
    }

    LOG_INFO(cli_ctx->user_id, "LOGIN_ATTEMPT", "Handling login for user: %s", payload.username);
    
    int32_t user_id = -1;
    int64_t balance = 0;
    int32_t login_success = db_login_user(cli_ctx->db_conn, payload.username, payload.password, &user_id, &balance);

    // 3. Prepare the response
    if (login_success) {
        res_payload.status = 0; // 0 for success
        strncpy(res_payload.message, "Login successful", sizeof(res_payload.message) - 1);
        res_payload.user_id = user_id;
        client_manager_update_user_id(cli_ctx->sockfd, user_id); // Update user_id in client context
    } else {
        res_payload.status = 1; // 1 for failure
        strncpy(res_payload.message, "Invalid username or password", sizeof(res_payload.message) - 1);
        res_payload.user_id = 0;
    }

    // 4. Send the response back to the client
    send_response(cli_ctx->sockfd, LOGIN_RES, request_id, &res_payload, sizeof(LoginRes));
    LOG_INFO(user_id, "LOGIN_RESPONSE", "Login response sent for user: %s", payload.username);
}

void handle_register(client_context_t *cli_ctx, uint32_t request_id) {
    RegisterReq payload;
    RegisterRes res_payload;
    memset(&res_payload, 0, sizeof(RegisterRes));

    // 1. Read payload from client
    if (recv_all(cli_ctx->sockfd, &payload, sizeof(RegisterReq)) <= 0) {
        LOG_ERROR(cli_ctx->user_id, "RECV_PAYLOAD", "Failed to receive register payload.");
        return;
    }

    // 2. Hash password (see security warning in handle_login)
    
    // 3. Call DB function to register the user
    int32_t new_user_id = db_register_user(cli_ctx->db_conn, payload.username, payload.password, payload.email, payload.bank_account, payload.bank_name);

    // 4. Prepare and send the response
    if (new_user_id > 0) {
        res_payload.status = 0; // Success
        strncpy(res_payload.message, "Registration successful. You can now log in.", sizeof(res_payload.message) - 1);
    } else {
        res_payload.status = 1; // Fail
        // The database might fail for various reasons (e.g., username already exists).
        strncpy(res_payload.message, "Registration failed. The username may already be taken.", sizeof(res_payload.message) - 1);
    }
    
    send_response(cli_ctx->sockfd, REGISTER_RES, request_id, &res_payload, sizeof(RegisterRes));
}
