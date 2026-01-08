#ifndef BYTE_ORDER_H
#define BYTE_ORDER_H

#include <stdint.h>
#include <arpa/inet.h>

// Network byte order conversion for 64-bit integers
static inline uint64_t htonll_s(uint64_t value) {
    return value;  // No conversion - keep host byte order
}

static inline uint64_t ntohll_s(uint64_t value) {
    return value;  // No conversion - keep host byte order
}

#endif
