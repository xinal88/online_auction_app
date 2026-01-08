#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <stdbool.h>

#include "protocol.h"
#include "protocol_payloads.h"
#include "protocol_types.h"
#include "utils.h" 

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 5500
#define BUFFER_SIZE 4096

int client_sockfd = -1;
uint32_t request_counter = 0;

// Global state for the client
static volatile int32_t g_user_id = -1;
static volatile int64_t g_balance = 0;
static volatile int32_t g_room_id = -1;
static volatile int32_t g_current_room_creator_id = -1;


// Globals for user info synchronization
static GetUserInfoRes g_user_info;
static volatile bool g_user_info_response_received = false;

typedef struct {
    uint32_t item_id;
    char item_name[100];
    // Add other fields if needed
} ItemCache;

#define MAX_ITEMS_IN_ROOM 100
static ItemCache g_item_cache[MAX_ITEMS_IN_ROOM];
static int g_item_count = 0;

// Function to find item name from cache
const char* get_item_name(uint32_t item_id) {
    for (int i = 0; i < g_item_count; i++) {
        if (g_item_cache[i].item_id == item_id) {
            return g_item_cache[i].item_name;
        }
    }
    return "Unknown Item";
}



void show_logged_out_menu() {
    printf("\n--- Main Menu ---\n");
    printf("1. Login\n");
    printf("2. Register\n");
    printf("3. Exit\n");
    printf("> ");
}

void show_logged_in_menu() {
    printf("\n--- User Menu (User ID: %d, Balance: %ld) ---\n", g_user_id, g_balance);
    printf("1. Deposit Money\n");
    printf("2. Redeem Money\n");
    printf("3. View Auction History\n");
    printf("4. Get User Info\n");
    printf("5. Update User Info\n");
    printf("6. List Rooms\n");
    printf("7. Create Room\n");
    printf("8. Join Room\n");
    printf("9. Search for rooms by name\n");
    printf("10. Search for auction items\n");
    printf("11. Search for auction items by time range\n");
    printf("12. Logout\n");
    printf("> ");
}

void show_in_room_menu() {
    printf("\n--- In Room Menu (User: %d, Room: %d) ---\n", g_user_id, g_room_id);
    if (g_user_id == g_current_room_creator_id) {
        printf("0. Create Item\n");
        printf("1. Delete Item\n");
    }
    printf("2. View Items in Room\n");
    printf("3. Leave Room\n");
    printf("4. Chat\n");
    printf("5. Bid on Item\n");
    printf("6. Buy Now\n");
    if (g_user_id == g_current_room_creator_id) {
        printf("7. Start Auction\n");
    }
    printf("> ");
}

// Function to get user input safely
void get_input(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline
    }
}

// Thread function to receive messages from the server
void *receive_messages(void *arg) {
    int sockfd = *(int *)arg;
    MessageHeader header;
    void *payload_buffer = malloc(BUFFER_SIZE); // Max payload size
    if (!payload_buffer) {
        perror("Failed to allocate payload buffer");
        return NULL;
    }

    while (1) {
        // Read header
        int n = recv_all(sockfd, &header, sizeof(MessageHeader));
        if (n <= 0) {
            printf("\nServer disconnected. Please restart the client to reconnect.\n");
            exit(0); 
        }

        // Read payload
        if (header.payload_length > 0) {
            if (recv_all(sockfd, payload_buffer, header.payload_length) <= 0) {
                printf("\nServer disconnected during payload receive. Please restart the client to reconnect.\n");
                exit(0);
            }
        }
        
        if (header.type == CHAT_NOTIFY) {
            ChatNotify *notify = (ChatNotify*) payload_buffer;
            printf("\r> %s: %s\n> ", notify->sender_name, notify->text);
            fflush(stdout);
            continue;
        }
        
        printf("\n--- Server Message (Type: 0x%02X, ReqID: %u) ---\n", header.type, header.request_id);

        switch (header.type) {
            case LOGIN_RES: {
                LoginRes *res = (LoginRes *)payload_buffer;
                printf("LOGIN_RES: Status: %d, Message: %s, User ID: %u\n", res->status, res->message, res->user_id);
                if (res->status == 0) {
                    g_user_id = res->user_id;
                }
                break;
            }
            case REGISTER_RES: {
                RegisterRes *res = (RegisterRes *)payload_buffer;
                printf("REGISTER_RES: Status: %d, Message: %s\n", res->status, res->message);
                break;
            }
            case DEPOSIT_RES: {
                MoneyRes *res = (MoneyRes *)payload_buffer;
                printf("DEPOSIT_RES: Status: %d, Message: %s, New Balance: %ld\n", res->status, res->message, res->new_balance);
                if (res->status == 0) {
                    g_balance = res->new_balance;
                }
                break;
            }
            case REDEEM_RES: {
                MoneyRes *res = (MoneyRes *)payload_buffer;
                printf("REDEEM_RES: Status: %d, Message: %s, New Balance: %ld\n", res->status, res->message, res->new_balance);
                 if (res->status == 0) {
                    g_balance = res->new_balance;
                }
                break;
            }
            case VIEW_HISTORY_RES: {
                ViewHistoryRes *res = (ViewHistoryRes *)payload_buffer;
                if (res->status == 0) {
                    if (res->count == 0) {
                        printf("Your auction history is empty.\n");
                    } else {
                        printf("Retrieved %u item(s) from your auction history:\n", res->count);
                    }
                } else {
                    printf("Failed to retrieve auction history: %s\n", res->message);
                }
                break;
            }
            case BID_HISTORY_ITEM_NOTIFY: {
                BidHistoryInfo *item = (BidHistoryInfo *)payload_buffer;
                printf("  - At %s, you bid %ld on item '%s'\n", item->bid_time, item->bid_amount, item->item_name);
                break;
            }
            case GET_USER_INFO_RES: {
                GetUserInfoRes *res = (GetUserInfoRes *)payload_buffer;
                if (res->status == 0) {
                    printf("User Info:\n");
                    printf("  - Username: %s\n", res->username);
                    printf("  - Email: %s\n", res->email);
                    printf("  - Bank Account: %s\n", res->bank_account);
                    printf("  - Bank Name: %s\n", res->bank_name);
                    printf("  - Balance: %ld\n", res->balance);
                    g_balance = res->balance; // Update global balance
                    
                    // For the update menu sync
                    memcpy(&g_user_info, res, sizeof(GetUserInfoRes));
                    g_user_info_response_received = true;

                } else {
                    printf("Failed to get user info: %s\n", res->message);
                }
                break;
            }
            case UPDATE_USER_INFO_RES: {
                UpdateUserInfoRes *res = (UpdateUserInfoRes *)payload_buffer;
                printf("UPDATE_USER_INFO_RES: Status: %d, Message: %s\n", res->status, res->message);
                break;
            }
            case CREATE_ROOM_RES: {
                CreateRoomRes *res = (CreateRoomRes *)payload_buffer;
                printf("CREATE_ROOM_RES: Status: %d, Message: %s, Room ID: %u\n", res->status, res->message, res->room_id);
                if (res->status == 0) {
                    g_room_id = res->room_id;
                    g_current_room_creator_id = g_user_id; // The creator is the current user
                }
                break;
            }
            case LIST_ROOMS_RES: {
                ListRoomsRes *res = (ListRoomsRes *)payload_buffer;
                if (res->status == 0) {
                    if (res->count == 0) {
                        printf("There are no active rooms.\n");
                    } else {
                        printf("Retrieved %u active room(s):\n", res->count);
                    }
                } else {
                    printf("Failed to retrieve rooms: %s\n", res->message);
                }
                break;
            }
            case ROOM_INFO_NOTIFY: {
                RoomInfo *item = (RoomInfo *)payload_buffer;
                printf("  - Room %u: %s (%s) (Creator ID: %u) | Users: %u\n", item->room_id, item->name, item->room_type, item->created_by, item->user_count);
                break;
            }
            case JOIN_ROOM_RES: {
                JoinRoomRes *res = (JoinRoomRes *)payload_buffer;
                printf("JOIN_ROOM_RES: Status: %d, Message: %s\n", res->status, res->message);
                if (res->status == 0) {
                    g_current_room_creator_id = res->creator_id;
                } else {
                    g_room_id = -1; // Join failed, so reset tentative room ID
                }
                break;
            }
            case LEAVE_ROOM_RES: {
                LeaveRoomRes *res = (LeaveRoomRes *)payload_buffer;
                printf("LEAVE_ROOM_RES: Status: %d, Message: %s\n", res->status, res->message);
                if (res->status == 0) {
                    g_room_id = -1;
                    g_current_room_creator_id = -1;
                }
                break;
            }
            case SEARCH_ITEM_RES: {
                SearchItemRes *res = (SearchItemRes *)payload_buffer;
                if (res->status == 0) {
                    if (res->count == 0) {
                        printf("No items found matching your query.\n");
                    } else {
                        printf("Found %u item(s) matching your query:\n", res->count);
                    }
                } else {
                    printf("Failed to perform search: %s\n", res->message);
                }
                break;
            }
            case SEARCH_ITEM_BY_TIME_RES: {
                SearchItemRes *res = (SearchItemRes *)payload_buffer;
                if (res->status == 0) {
                    if (res->count == 0) {
                        printf("No items found matching your query.\n");
                    } else {
                        printf("Found %u item(s) matching your query:\n", res->count);
                    }
                } else {
                    printf("Failed to perform search: %s\n", res->message);
                }
                break;
            }
            case VIEW_ITEMS_RES: {
                ViewItemsRes *res = (ViewItemsRes *)payload_buffer;
                 if (res->status == 0) {
                    g_item_count = 0;
                    if (res->count == 0) {
                        printf("There are no items in this room.\n");
                    } else {
                        printf("Retrieved %u item(s) in this room:\n", res->count);
                    }
                } else {
                    printf("Failed to retrieve items: %s\n", res->message);
                }
                break;
            }
            case ITEM_INFO_NOTIFY: {
                ItemInfo *item = (ItemInfo *)payload_buffer;
                printf("  - Item %u: %s (%s) | Price: %ld | Buy Now: %ld [%s]\n", 
                    item->item_id, item->item_name, item->description, 
                    item->current_price, item->buy_now_price, item->status);
                if (g_item_count < MAX_ITEMS_IN_ROOM) {
                    g_item_cache[g_item_count].item_id = item->item_id;
                    strncpy(g_item_cache[g_item_count].item_name, item->item_name, sizeof(g_item_cache[g_item_count].item_name) - 1);
                    g_item_count++;
                }
                break;
            }
            case TIMER_UPDATE: {
                TimerUpdate *update = (TimerUpdate *)payload_buffer;
                const char* item_name = get_item_name(update->item_id);
                printf("\r[Auction] Item '%s' (ID: %u) - Time left: %u seconds\n> ", item_name, update->item_id, update->remaining_sec);
                fflush(stdout);
                break;
            }
            case ITEM_SOLD: {
                ItemSold *sold_info = (ItemSold *)payload_buffer;
                const char* item_name = get_item_name(sold_info->item_id);
                if (sold_info->winner_id == g_user_id) {
                    printf("\n[Auction] Congratulations! You won item '%s' (ID: %u) for %ld VND.\n", item_name, sold_info->item_id, sold_info->final_price);
                } else if (sold_info->winner_id == 0) {
                    printf("\n[Auction] Item '%s' (ID: %u) auction has expired without a winner.\n", item_name, sold_info->item_id);
                } else {
                    printf("\n[Auction] Item '%s' (ID: %u) was sold to %s for %ld VND.\n", item_name, sold_info->item_id, sold_info->winner_name, sold_info->final_price);
                }

                // Remove sold item from cache
                int found_item_idx = -1;
                for (int i = 0; i < g_item_count; i++) {
                    if (g_item_cache[i].item_id == sold_info->item_id) {
                        found_item_idx = i;
                        break;
                    }
                }
                if (found_item_idx != -1) {
                    for (int i = found_item_idx; i < g_item_count - 1; i++) {
                        g_item_cache[i] = g_item_cache[i + 1];
                    }
                    g_item_count--;
                }
                break;
            }
            case AUCTION_FINISHED_NOTIFY: {
                AuctionFinishedNotify *notify = (AuctionFinishedNotify *)payload_buffer;
                if (notify->has_more_items) {
                    printf("The next auction will begin in 10 seconds...\n");
                    for (int i = 10; i > 0; i--) {
                        printf("\r%d...", i);
                        fflush(stdout);
                        sleep(1);
                    }
                } else {
                    printf("There are no more items for auction in this room.\n");
                }
                break;
            }
            case CHAT_NOTIFY: {
                ChatNotify *notify = (ChatNotify *)payload_buffer;
                printf("\r> %s: %s\n> ", notify->sender_name, notify->text);
                fflush(stdout);
                break; // Changed from continue to break to respect the loop structure
            }
            case USER_LEFT_NOTIFY: {
                UserLeftNotify *notify = (UserLeftNotify *)payload_buffer;
                if (notify->user_id == g_user_id) {
                     printf("\n!!! You have been removed from the room (joined from another session) !!!\n");
                     g_room_id = -1;
                     g_current_room_creator_id = -1;
                     show_logged_in_menu(); // Display the menu immediately
                     fflush(stdout);
                } else {
                     printf("  - User %s (ID: %u) has left the room.\n", notify->username, notify->user_id);
                }
                break;
            }
            case CREATE_ITEM_RES: {
                CreateItemRes *res = (CreateItemRes *)payload_buffer;
                printf("CREATE_ITEM_RES: Status: %d, Message: %s, Item ID: %u\n", res->status, res->message, res->item_id);
                break;
            }
            case DELETE_ITEM_RES: {
                DeleteItemRes *res = (DeleteItemRes *)payload_buffer;
                printf("DELETE_ITEM_RES: Status: %d, Message: %s\n", res->status, res->message);
                break;
            }
            case BID_RES: {
                BidRes *res = (BidRes *)payload_buffer;
                printf("BID_RES: Status: %d, Message: %s\n", res->status, res->message);
                break;
            }
            case BUY_NOW_RES: {
                BuyNowRes *res = (BuyNowRes *)payload_buffer;
                printf("BUY_NOW_RES: Status: %d, Message: %s\n", res->status, res->message);
                break;
            }
            case START_AUCTION_RES: {
                StartAuctionRes *res = (StartAuctionRes *)payload_buffer;
                printf("START_AUCTION_RES: Status: %d, Message: %s\n", res->status, res->message);
                break;
            }
            case BID_NOTIFY: {
                BidNotify *notify = (BidNotify *)payload_buffer;
                const char* item_name = get_item_name(notify->item_id);
                printf("\r[Auction] %s bid %ld VND on item '%s' (ID: %u)\n> ",
                       notify->winner_name, notify->new_price, item_name, notify->item_id);
                fflush(stdout);
                break;
            }
            default:
                printf("Unknown response type: 0x%02X\n", header.type);
                break;
        }
        printf("----------------------------------------\n\n> ");
        fflush(stdout);

    }

    free(payload_buffer);
    return NULL;
}

void send_message(MessageType type, void* payload, uint32_t payload_length) {
    if (client_sockfd == -1) {
        printf("Not connected to server.\n");
        return;
    }

    MessageHeader header;
    header.type = type;
    header.request_id = ++request_counter;
    header.payload_length = payload_length;

    if (send_all(client_sockfd, &header, sizeof(MessageHeader)) <= 0) {
        perror("Failed to send header");
        return;
    }
    if (payload_length > 0) {
        if (send_all(client_sockfd, payload, payload_length) <= 0) {
            perror("Failed to send payload");
            return;
        }
    }
}

void handle_search_items() {
    SearchItemReq req;
    get_input("Enter search query (leave blank to list all): ", req.query, sizeof(req.query));
    send_message(SEARCH_ITEM_REQ, &req, sizeof(SearchItemReq));
}

void handle_search_items_by_time() {
    SearchItemByTimeReq req;
    get_input("Enter start time (YYYY-MM-DD HH:MM:SS): ", req.start_time, sizeof(req.start_time));
    get_input("Enter end time (YYYY-MM-DD HH:MM:SS): ", req.end_time, sizeof(req.end_time));
    send_message(SEARCH_ITEM_BY_TIME_REQ, &req, sizeof(SearchItemByTimeReq));
}

void handle_register() {
    RegisterReq req;
    char buffer[BUFFER_SIZE];

    get_input("Enter username: ", req.username, sizeof(req.username));
    get_input("Enter password: ", req.password, sizeof(req.password));
    get_input("Enter email: ", req.email, sizeof(req.email));
    
    get_input("Enter bank account (optional): ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) strncpy(req.bank_account, buffer, sizeof(req.bank_account) - 1); else req.bank_account[0] = '\0';

    get_input("Enter bank name (optional): ", buffer, sizeof(buffer));
    if (strlen(buffer) > 0) strncpy(req.bank_name, buffer, sizeof(req.bank_name) - 1); else req.bank_name[0] = '\0';

    send_message(REGISTER_REQ, &req, sizeof(RegisterReq));
}

void handle_login() {
    LoginReq req;
    get_input("Enter username: ", req.username, sizeof(req.username));
    get_input("Enter password: ", req.password, sizeof(req.password));
    send_message(LOGIN_REQ, &req, sizeof(LoginReq));
}

void handle_deposit() {
    MoneyReq req;
    char amount_str[BUFFER_SIZE];
    
    get_input("Enter amount to deposit: ", amount_str, sizeof(amount_str));
    long long amount = atoll(amount_str);

    if (amount <= 0) {
        printf("Invalid deposit amount.\n");
        return;
    }

    req.user_id = g_user_id;
    req.amount = amount;
    send_message(DEPOSIT_REQ, &req, sizeof(MoneyReq));
}

void handle_redeem() {
    MoneyReq req;
    char amount_str[BUFFER_SIZE];

    printf("Current balance: %ld\n", g_balance);
    get_input("Enter amount to redeem: ", amount_str, sizeof(amount_str));
    long long amount = atoll(amount_str);

    if (amount <= 0) {
        printf("Invalid redeem amount.\n");
        return;
    }
    if (amount > g_balance) {
        printf("Redeem amount exceeds current balance.\n");
        return;
    }

    req.user_id = g_user_id;
    req.amount = amount;
    send_message(REDEEM_REQ, &req, sizeof(MoneyReq));
}

void handle_view_history() {
    ViewHistoryReq req;
    req.user_id = g_user_id;
    send_message(VIEW_HISTORY_REQ, &req, sizeof(ViewHistoryReq));
}

void handle_get_user_info() {
    GetUserInfoReq req;
    req.user_id = g_user_id;
    send_message(GET_USER_INFO_REQ, &req, sizeof(GetUserInfoReq));
}

void handle_update_user_info_menu() {
    // 1. Fetch current user info first
    printf("Fetching current user info...\n");
    g_user_info_response_received = false;
    handle_get_user_info();

    // 2. Wait for the response
    int attempts = 0;
    while (!g_user_info_response_received && attempts < 50) { // Wait for max 5 seconds
        usleep(100000); // 100ms
        attempts++;
    }

    if (!g_user_info_response_received) {
        printf("Failed to fetch user info in time. Please try again.\n");
        return;
    }

    // 3. Enter the sub-menu loop
    char buffer[BUFFER_SIZE];
    char choice_str[10];
    int choice;

    while (1) {
        printf("\n--- Update User Info ---\n");
        printf("1. Email: %s\n", g_user_info.email);
        printf("2. Bank Account: %s\n", g_user_info.bank_account);
        printf("3. Bank Name: %s\n", g_user_info.bank_name);
        printf("4. Save Changes\n");
        printf("5. Cancel\n");
        printf("> ");

        if (fgets(choice_str, sizeof(choice_str), stdin) == NULL) continue;
        choice = atoi(choice_str);

        switch (choice) {
            case 1:
                get_input("Enter new email: ", buffer, sizeof(buffer));
                strncpy(g_user_info.email, buffer, sizeof(g_user_info.email) - 1);
                break;
            case 2:
                get_input("Enter new bank account: ", buffer, sizeof(buffer));
                strncpy(g_user_info.bank_account, buffer, sizeof(g_user_info.bank_account) - 1);
                break;
            case 3:
                get_input("Enter new bank name: ", buffer, sizeof(buffer));
                strncpy(g_user_info.bank_name, buffer, sizeof(g_user_info.bank_name) - 1);
                break;
            case 4: {
                UpdateUserInfoReq req;
                req.user_id = g_user_id;
                strncpy(req.email, g_user_info.email, sizeof(req.email) - 1);
                strncpy(req.bank_account, g_user_info.bank_account, sizeof(req.bank_account) - 1);
                strncpy(req.bank_name, g_user_info.bank_name, sizeof(req.bank_name) - 1);
                send_message(UPDATE_USER_INFO_REQ, &req, sizeof(UpdateUserInfoReq));
                printf("Update request sent.\n");
                return; // Exit the function
            }
            case 5:
                printf("Update cancelled.\n");
                return; // Exit the function
            default:
                printf("Invalid choice.\n");
                break;
        }
    }
}

void handle_list_rooms() {
    ListRoomsReq req; // Empty payload
    send_message(LIST_ROOMS_REQ, &req, sizeof(ListRoomsReq));
}

void handle_search_rooms_by_name() {
    SearchRoomByNameReq req;
    get_input("Enter room name to search: ", req.query, sizeof(req.query));
    send_message(SEARCH_ROOM_BY_NAME_REQ, &req, sizeof(SearchRoomByNameReq));
}

void handle_create_room() {
    CreateRoomReq req;
    req.user_id = g_user_id;
    get_input("Enter room name: ", req.name, sizeof(req.name));
    get_input("Enter room description: ", req.description, sizeof(req.description));

    char room_type_str[10];
    get_input("Enter room type (public/private): ", room_type_str, sizeof(room_type_str));
    strncpy(req.room_type, room_type_str, sizeof(req.room_type) - 1);

    if (strcmp(req.room_type, "private") == 0) {
        get_input("Enter 6-digit PIN: ", req.pin, sizeof(req.pin));
    } else {
        req.pin[0] = '\0';
    }

    send_message(CREATE_ROOM_REQ, &req, sizeof(CreateRoomReq));
}

void handle_join_room() {
    JoinRoomReq req;
    char room_id_str[10];
    get_input("Enter Room ID to join: ", room_id_str, sizeof(room_id_str));
    
    req.user_id = g_user_id;
    req.room_id = atoi(room_id_str);
    g_room_id = req.room_id; // Tentatively set room ID. Will be unset if server rejects.

    get_input("Enter PIN (if required): ", req.pin, sizeof(req.pin));

    send_message(JOIN_ROOM_REQ, &req, sizeof(JoinRoomReq));
}

void handle_leave_room() {
    LeaveRoomReq req;
    req.user_id = g_user_id;
    req.room_id = g_room_id;
    send_message(LEAVE_ROOM_REQ, &req, sizeof(LeaveRoomReq));
}

void handle_view_items() {
    ViewItemsReq req;
    req.user_id = g_user_id;
    req.room_id = g_room_id;
    send_message(VIEW_ITEMS_REQ, &req, sizeof(ViewItemsReq));
}

void handle_create_item() {
    CreateItemReq req;
    char price_buf[50];

    req.user_id = g_user_id;
    req.room_id = g_room_id;
    get_input("Enter item name: ", req.name, sizeof(req.name));
    get_input("Enter item description: ", req.description, sizeof(req.description));
    
    get_input("Enter starting price: ", price_buf, sizeof(price_buf));
    req.start_price = atoll(price_buf);

    get_input("Enter buy-now price (optional, 0 if none): ", price_buf, sizeof(price_buf));
    req.buy_now_price = atoll(price_buf);

    if (req.buy_now_price != 0 && req.buy_now_price < req.start_price + 10000) {
        printf("Error: Buy now price must be at least start price + 10000.\n");
        return;
    }
    
    get_input("Enter auction duration in seconds: ", price_buf, sizeof(price_buf));
    req.duration_sec = atoi(price_buf);

    send_message(CREATE_ITEM_REQ, &req, sizeof(CreateItemReq));
}

void handle_delete_item() {
    DeleteItemReq req;
    char item_id_str[10];

    get_input("Enter ID of item to delete: ", item_id_str, sizeof(item_id_str));
    req.item_id = atoi(item_id_str);
    req.user_id = g_user_id; // The server will verify this user is the creator
    send_message(DELETE_ITEM_REQ, &req, sizeof(DeleteItemReq));
}

void handle_chat() {
    ChatReq req;
    req.user_id = g_user_id;
    req.room_id = g_room_id;
    get_input("Enter message: ", req.text, sizeof(req.text));
    if (strlen(req.text) > 0) {
        send_message(CHAT_REQ, &req, sizeof(ChatReq));
    }
}

void handle_bid() {
    BidReq req;
    char item_id_str[10];
    char amount_str[20];

    get_input("Enter Item ID to bid on: ", item_id_str, sizeof(item_id_str));
    get_input("Enter your bid amount: ", amount_str, sizeof(amount_str));

    req.user_id = g_user_id;
    req.item_id = atoi(item_id_str);
    req.bid_amount = atoll(amount_str);

    send_message(BID_REQ, &req, sizeof(BidReq));
}

void handle_buy_now() {
    BuyNowReq req;
    char item_id_str[10];

    get_input("Enter Item ID to buy now: ", item_id_str, sizeof(item_id_str));

    req.user_id = g_user_id;
    req.item_id = atoi(item_id_str);

    send_message(BUY_NOW_REQ, &req, sizeof(BuyNowReq));
}

void handle_start_auction() {
    StartAuctionReq req;
    req.user_id = g_user_id;
    req.room_id = g_room_id;
    send_message(START_AUCTION_REQ, &req, sizeof(StartAuctionReq));
}


int main() {
    struct sockaddr_in server_addr;
    pthread_t recv_thread;

    printf("Connecting to Online Auction Server...\n");

    client_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sockfd == -1) {
        perror("Socket creation failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        close(client_sockfd);
        return 1;
    }

    if (connect(client_sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Connection failed");
        close(client_sockfd);
        return 1;
    }
    printf("Connected to server %s:%d\n", SERVER_IP, SERVER_PORT);

    if (pthread_create(&recv_thread, NULL, receive_messages, &client_sockfd) != 0) {
        perror("Failed to create receive thread");
        close(client_sockfd);
        return 1;
    }
    pthread_detach(recv_thread);

    char choice_str[10];
    int choice;

    while (1) {
        if (g_user_id == -1) {
            show_logged_out_menu();
            if (fgets(choice_str, sizeof(choice_str), stdin) == NULL) break;
            if (sscanf(choice_str, "%d", &choice) != 1) {
                printf("Invalid input.\n");
                continue;
            }
            switch (choice) {
                case 1: handle_login(); break;
                case 2: handle_register(); break;
                case 3:
                    if (client_sockfd != -1) close(client_sockfd);
                    printf("Exiting client.\n");
                    return 0;
                default: printf("Invalid choice.\n"); break;
            }
        } else if (g_room_id != -1) {
            show_in_room_menu();
            if (fgets(choice_str, sizeof(choice_str), stdin) == NULL) break;
            if (sscanf(choice_str, "%d", &choice) != 1) {
                printf("Invalid input.\n");
                continue;
            }
            switch (choice) {
                case 0:
                    if (g_user_id == g_current_room_creator_id) handle_create_item();
                    else printf("Invalid choice.\n");
                    break;
                case 1:
                    if (g_user_id == g_current_room_creator_id) handle_delete_item();
                     else printf("Invalid choice.\n");
                    break;
                case 2: handle_view_items(); break;
                case 3: handle_leave_room(); break;
                case 4: handle_chat(); break;
                case 5: handle_bid(); break;
                case 6: handle_buy_now(); break;
                case 7:
                    if (g_user_id == g_current_room_creator_id) handle_start_auction();
                    else printf("Invalid choice.\n");
                    break;
                default: printf("Invalid choice.\n"); break;
            }
        } else {
            show_logged_in_menu();
            if (fgets(choice_str, sizeof(choice_str), stdin) == NULL) break;
            if (sscanf(choice_str, "%d", &choice) != 1) {
                printf("Invalid input.\n");
                continue;
            }
            switch (choice) {
                case 1: handle_deposit(); break;
                case 2: handle_redeem(); break;
                case 3: handle_view_history(); break;
                case 4: handle_get_user_info(); break;
                case 5: handle_update_user_info_menu(); break;
                case 6: handle_list_rooms(); break;
                case 7: handle_create_room(); break;
                case 8: handle_join_room(); break;
                case 9: handle_search_rooms_by_name(); break;
                case 10: handle_search_items(); break;
                case 11: handle_search_items_by_time(); break;
                case 12:
                    g_user_id = -1;
                    g_balance = 0;
                    g_room_id = -1;
                    g_current_room_creator_id = -1;
                    printf("Logged out.\n");
                    break;
                default: printf("Invalid choice.\n"); break;
            }
        }
        usleep(100000); // 100ms
    }

    return 0;
}