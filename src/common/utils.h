#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <time.h>
#include <stdarg.h>
#include <stddef.h> // For size_t

/* Logging levels */
typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR
} LogLevel;

/* Initialize logging system */
void log_init(const char *filename);

/* Close logging system */
void log_cleanup(void);

/* Log a message with specified level */
void log_message(LogLevel level, int user_id, const char* action, const char *format, ...);

/* Convenience macros */
#define LOG_DEBUG(uid, act, fmt, ...) log_message(LOG_LEVEL_DEBUG, uid, act, fmt, ##__VA_ARGS__)
#define LOG_INFO(uid, act, fmt, ...)  log_message(LOG_LEVEL_INFO, uid, act, fmt, ##__VA_ARGS__)
#define LOG_WARN(uid, act, fmt, ...)  log_message(LOG_LEVEL_WARN, uid, act, fmt, ##__VA_ARGS__)
#define LOG_ERROR(uid, act, fmt, ...) log_message(LOG_LEVEL_ERROR, uid, act, fmt, ##__VA_ARGS__)

// Basic string hashing function (djb2)
void hash_password(const char *str, char *hash_buffer, size_t buffer_size);

// Network utility functions
int recv_all(int sockfd, void *buffer, size_t length);
int send_all(int sockfd, const void *buffer, size_t length);

#endif
