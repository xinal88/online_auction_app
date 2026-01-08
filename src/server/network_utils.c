#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <time.h> // Required for getting the timestamp
#include "network_utils.h"
#include "../common/utils.h" // Include common utilities for recv_all and send_all

// Helper function to send a complete message (header + payload)
void send_response(int sockfd, MessageType type, uint32_t request_id, void* payload, uint32_t payload_size) {
    MessageHeader header;
    header.type = type;
    header.request_id = request_id;
    header.payload_length = payload_size;
    header.timestamp = (uint64_t)time(NULL); // Set the current UNIX timestamp

    // Send header
    if (send_all(sockfd, &header, sizeof(MessageHeader)) < 0) {
        perror("Send header failed");
        return;
    }

    // Send payload if it exists
    if (payload_size > 0 && payload != NULL) {
        if (send_all(sockfd, payload, payload_size) < 0) {
            perror("Send payload failed");
        }
    }
}
