# Compiler
CC = gcc

# Source directories
DATA_DIR    = data
SRC_DIR     = src
SERVER_DIR  = $(SRC_DIR)/server
CLIENT_DIR  = $(SRC_DIR)/client
HANDLER_DIR = $(SERVER_DIR)/handler
COMMON_DIR  = $(SRC_DIR)/common

# Compiler flags: 
CFLAGS = -Wall -pthread -I$(COMMON_DIR) -I$(SERVER_DIR) -I$(HANDLER_DIR) -I/usr/include/postgresql

# Libraries (PostgreSQL)
LIBS = -lpq

# Server source files (.c)
SERVER_SRCS = $(SERVER_DIR)/server.c \
              $(SERVER_DIR)/network_utils.c \
              $(SERVER_DIR)/db_adapter.c \
              $(SERVER_DIR)/client_manager.c \
              $(SERVER_DIR)/auction_timer.c \
              $(HANDLER_DIR)/auth_service.c \
              $(HANDLER_DIR)/account_service.c \
              $(HANDLER_DIR)/in_service.c \
              $(HANDLER_DIR)/out_service.c \
              $(COMMON_DIR)/utils.c

# Client source files (.c)
CLIENT_SRCS = $(CLIENT_DIR)/cli.c \
              $(COMMON_DIR)/utils.c

# Output executable names
SERVER_TARGET = server
CLIENT_TARGET = client

# Phony targets (not actual files)
.PHONY: all clean

# Default rule to build all targets
all: $(SERVER_TARGET) $(CLIENT_TARGET)

# Build the server
$(SERVER_TARGET): $(SERVER_SRCS)
	$(CC) $(CFLAGS) -o $(SERVER_TARGET) $(SERVER_SRCS) $(LIBS)

# Build the client
$(CLIENT_TARGET): $(CLIENT_SRCS)
	$(CC) $(CFLAGS) -o $(CLIENT_TARGET) $(CLIENT_SRCS)

# Cleanup rule
clean:
	rm -f $(SERVER_TARGET) $(CLIENT_TARGET)