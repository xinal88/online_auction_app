#ifndef NETWORK_UTILS_H
#define NETWORK_UTILS_H

#include <stddef.h>
#include "../common/protocol.h" // For MessageType and MessageHeader

void send_response(int sockfd, MessageType type, uint32_t request_id, void* payload, uint32_t payload_size);

#endif
