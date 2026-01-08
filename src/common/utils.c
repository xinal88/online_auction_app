#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>

static FILE *log_file = NULL;
static pthread_mutex_t log_lock = PTHREAD_MUTEX_INITIALIZER;

static const char* level_to_string(LogLevel level) {
    switch (level) {
        case LOG_LEVEL_DEBUG: return "DEBUG";
        case LOG_LEVEL_INFO:  return "INFO";
        case LOG_LEVEL_WARN:  return "WARN";
        case LOG_LEVEL_ERROR: return "ERROR";
        default:              return "UNKNOWN";
    }
}

void log_init(const char *filename) {
    pthread_mutex_lock(&log_lock);
    if (log_file) {
        fclose(log_file);
    }
    log_file = fopen(filename, "a");
    pthread_mutex_unlock(&log_lock);
}

void log_cleanup(void) {
    pthread_mutex_lock(&log_lock);
    if (log_file) {
        fclose(log_file);
        log_file = NULL;
    }
    pthread_mutex_unlock(&log_lock);
}

void log_message(LogLevel level, int user_id, const char* action, const char *format, ...) {
    pthread_mutex_lock(&log_lock);
    
    time_t now = time(NULL);
    struct tm *timeinfo = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    FILE *output = log_file ? log_file : stderr;
    fprintf(output, "[%s] [%s] ", timestamp, level_to_string(level));

    if (user_id != -1) {
        fprintf(output, "[User: %d] ", user_id);
    } else {
        fprintf(output, "[User: N/A] ");
    }
    
    if (action) {
        fprintf(output, "[%s] ", action);
    }

    va_list args;
    va_start(args, format);
    vfprintf(output, format, args);
    va_end(args);
    
    fprintf(output, "\n");
    fflush(output);
    
    pthread_mutex_unlock(&log_lock);
}

void hash_password(const char *str, char *hash_buffer, size_t buffer_size) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }
    snprintf(hash_buffer, buffer_size, "%lu", hash);
}

int recv_all(int sockfd, void *buffer, size_t length) {
    size_t bytes_received = 0;
    char *ptr = (char *)buffer;
    while (bytes_received < length) {
        ssize_t n = recv(sockfd, ptr + bytes_received, length - bytes_received, 0);
        if (n <= 0) return n; // 0: stop, -1: error
        bytes_received += n;
    }
    return bytes_received;
}

int send_all(int sockfd, const void *buffer, size_t length) {
    size_t bytes_sent = 0;
    const char *ptr = (const char *)buffer;
    while (bytes_sent < length) {
        ssize_t n = send(sockfd, ptr + bytes_sent, length - bytes_sent, 0);
        if (n == -1) return -1;
        bytes_sent += n;
    }
    return bytes_sent;
}
