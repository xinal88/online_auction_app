#ifndef PROTOCOL_PAYLOADS_H
#define PROTOCOL_PAYLOADS_H

#include <stdint.h>

// Cross-platform packing - ensure identical struct layout on all platforms
#if defined(_MSC_VER) || defined(__MINGW32__) || defined(__MINGW64__)
    #pragma pack(push, 1)
    #define PACKED_STRUCT
#else
    #define PACKED_STRUCT __attribute__((packed))
#endif

// Auth

typedef struct PACKED_STRUCT {
    char username[50];
    char password[50];
    char email[100];       
    char bank_account[50]; 
    char bank_name[100];    
} RegisterReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
} RegisterRes;


typedef struct PACKED_STRUCT {
    char username[50];
    char password[50];
} LoginReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint32_t user_id;
} LoginRes;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
} GetUserInfoReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    char username[50];
    char email[100];
    char bank_account[50];
    char bank_name[100];
    int64_t balance;
} GetUserInfoRes;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
    char email[100];
    char bank_account[50];
    char bank_name[100];
} UpdateUserInfoReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
} UpdateUserInfoRes;

// Account Management
typedef struct PACKED_STRUCT {
    uint32_t user_id;
    int64_t amount;
} MoneyReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    int64_t new_balance;
} MoneyRes;  // Also for RedeemRes


typedef struct PACKED_STRUCT {
    uint32_t user_id;
} ViewHistoryReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint16_t count;
} ViewHistoryRes;

// Outside-Room Actions
typedef struct PACKED_STRUCT {
    uint32_t user_id;
    char name[100];
    char description[256];
    char room_type[10];
    char pin[7];
} CreateRoomReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint32_t room_id;
} CreateRoomRes;

typedef struct PACKED_STRUCT {
    char query[100];
} ListRoomsReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint16_t count;
} ListRoomsRes;

typedef struct PACKED_STRUCT {
    char query[100];
} SearchRoomByNameReq;

typedef struct PACKED_STRUCT {
    char query[100];
} SearchItemReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint16_t count;
} SearchItemRes;

typedef struct PACKED_STRUCT {
    char start_time[20];
    char end_time[20];
} SearchItemByTimeReq;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t room_id;
    char pin[7];
} JoinRoomReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint32_t creator_id;
} JoinRoomRes;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t room_id;
} LeaveRoomReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
} LeaveRoomRes;

// In-Room Actions
typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t room_id;
} ViewItemsReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint16_t count;
} ViewItemsRes;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t item_id;
    int64_t bid_amount; // in VND
} BidReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
} BidRes;

typedef struct PACKED_STRUCT {
    uint32_t item_id;
    int64_t new_price;  // In VND
    uint32_t winner_id;
    char winner_name[50];
} BidNotify;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t item_id;
} BuyNowReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
} BuyNowRes;

typedef struct PACKED_STRUCT {
    char text[256];
    uint32_t user_id;
    uint32_t room_id;
} ChatReq;

typedef struct PACKED_STRUCT {
    uint32_t sender_id;
    char sender_name[50];
    char text[256];
} ChatNotify;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t room_id;
    char username[50];
} UserLeftNotify;

typedef struct PACKED_STRUCT {
    uint32_t user_id; // Added for authorization
    uint32_t room_id; // Added for specifying the room
    char name[100];
    char description[256];
    int64_t start_price;
    int64_t buy_now_price;
    uint32_t duration_sec;
    char image_url[500];  // URL of item image
} CreateItemReq;

typedef struct PACKED_STRUCT {
    uint32_t user_id; // Added for authorization
    uint32_t item_id;
} DeleteItemReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint32_t item_id;
} CreateItemRes;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
} DeleteItemRes;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t room_id;
} StartAuctionReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
} StartAuctionRes;


// Auction Events
typedef struct PACKED_STRUCT {
    uint32_t item_id;
    uint32_t remaining_sec;
} TimerUpdate;

typedef struct PACKED_STRUCT {
    uint32_t item_id;
    uint32_t winner_id;
    char winner_name[50];
    int64_t final_price;
} ItemSold;

typedef struct PACKED_STRUCT {
    _Bool has_more_items;
} AuctionFinishedNotify;




typedef struct PACKED_STRUCT {
    uint32_t room_id;
    char name[100];
    char room_type[10];
    char description[256];
    uint16_t user_count;
    uint8_t is_active;  // 1 if auction ongoing
    uint32_t created_by;
} RoomInfo;

typedef struct PACKED_STRUCT {
    uint32_t item_id;
    uint32_t room_id;
    char item_name[255];
    char description[256];
    int64_t current_price;
    int64_t buy_now_price;
    uint32_t remaining_sec; // Thời gian còn lại
    char status[50];        // 'scheduled', 'active', 'sold'...
    char image_url[500];    // Image path/URL
}
ItemInfo;

typedef struct PACKED_STRUCT {
    char bid_time[50];
    char item_name[100];
    int64_t bid_amount;
} BidHistoryInfo;

// Image Upload
typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t item_id;
    uint32_t file_size;
    char filename[256];
} UploadImageReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    char image_url[500];
} UploadImageRes;

// Notifications
typedef struct PACKED_STRUCT {
    uint32_t user_id;
} GetNotificationsReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint16_t count;
} GetNotificationsRes;

typedef struct PACKED_STRUCT {
    uint32_t notification_id;
    char type[50];
    char title[255];
    char message[256];
    uint32_t item_id;
    uint32_t room_id;
    uint8_t is_read;
} NotificationInfo;

typedef struct PACKED_STRUCT {
    uint32_t notification_id;
} MarkNotificationReadReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
} MarkNotificationReadRes;

typedef struct PACKED_STRUCT {
    uint32_t user_id;
    uint32_t item_id;
    char item_name[255];
    int64_t new_bid;
    char bidder_name[50];
} OutbidNotify;

// Room Statistics
typedef struct PACKED_STRUCT {
    uint32_t room_id;
} GetRoomStatsReq;

typedef struct PACKED_STRUCT {
    int32_t status;
    char message[100];
    uint32_t total_items;
    uint32_t active_items;
    uint32_t sold_items;
    uint32_t total_participants;
    int64_t total_revenue;
    uint32_t total_bids;
} GetRoomStatsRes;

#if defined(_MSC_VER) || defined(__MINGW32__) || defined(__MINGW64__)
    #pragma pack(pop)
#endif

#undef PACKED_STRUCT

#endif