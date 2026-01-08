# 🎯 Ứng Dụng Đấu Giá Trực Tuyến - Online Auction Application

Project for Network Programming course at HUST

> 📚 **Tìm tài liệu nhanh?** Xem [INDEX.md](INDEX.md) để dễ dàng tìm kiếm tài liệu theo chủ đề!

## 📋 Tổng Quan

Ứng dụng đấu giá trực tuyến với giao diện đồ họa hiện đại, hỗ trợ đấu giá realtime, chat, quản lý tài khoản và nhiều tính năng nâng cao.

### ✨ Tính Năng Chính

- ✅ **Đăng ký/Đăng nhập** với mã hóa password
- ✅ **Tạo và quản lý phòng đấu giá** (Public/Private)
- ✅ **Đấu giá realtime** với timer tự động
- ✅ **Buy Now** - Mua ngay không cần đấu giá
- ✅ **Chat trong phòng** - Giao tiếp realtime
- ✅ **Deposit/Redeem** - Quản lý số dư tài khoản
- ✅ **Lịch sử đấu giá** - Theo dõi các phiên đã tham gia
- ✅ **Thông báo** - Cảnh báo khi bị outbid
- ✅ **Hình ảnh sản phẩm** - Hiển thị ảnh từ URL

### 🏆 Điểm Số Đạt Được

**26/26 điểm** theo yêu cầu + **Bonus features**

## 🚀 Quick Start

Xem file [QUICKSTART.md](QUICKSTART.md) để chạy nhanh trong 5 phút!

## 📦 Dependencies

### Required
- **PostgreSQL** 12+ - Database
- **GCC** - C compiler
- **Qt 6** - GUI framework
- **libpq-dev** - PostgreSQL development libraries

### Installation

#### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install postgresql postgresql-contrib libpq-dev
sudo apt-get install qt6-base-dev qt6-tools-dev build-essential
```

#### macOS
```bash
brew install postgresql
brew install qt@6
```

#### Windows
- Download PostgreSQL from [postgresql.org](https://www.postgresql.org/download/)
- Download Qt from [qt.io](https://www.qt.io/download)
- Install MinGW or MSVC compiler

## 🗄️ Database Setup (PostgreSQL)

### 1. Install PostgreSQL
Ensure you have PostgreSQL installed on your system.

### 2. Create Database User
The `data/create_user.sql` script creates a PostgreSQL role named `trung` with password `123`.

```bash
psql -U postgres -f data/create_user.sql
```

### 3. Create Database
```bash
createdb -U trung auction
```

### 4. Apply Schema and Insert Data
```bash
psql -U trung -d auction -f data/schema.sql
psql -U trung -d auction -f data/data.sql
```

These commands will:
- `schema.sql`: Create all necessary tables (users, rooms, items, bids, etc.)
- `data.sql`: Populate tables with sample data for testing

## 🔨 Build Instructions

### Build Server (C)
```bash
make server
```

### Build CLI Client (C)
```bash
make client
```

### Build GUI Client (Qt)
```bash
cd src/ui
qmake auction_ui.pro
make
cd ../..
```

### Build All
```bash
make
cd src/ui && qmake auction_ui.pro && make && cd ../..
```

## ▶️ Running the Application

### Start Server
```bash
./server
```
Server will listen on port 8080.

### Start GUI Client
```bash
cd src/ui
./auction_ui        # Linux/macOS
# or
auction_ui.exe      # Windows
```

### Start CLI Client (Optional)
```bash
./client
```

## 👤 Test Accounts

| Username | Password | Balance | Description |
|----------|----------|---------|-------------|
| alice    | pass123  | 50,000,000 VND | Has 2 rooms with items |
| bob      | pass123  | 30,000,000 VND | Has luxury items room |
| charlie  | pass123  | 15,000,000 VND | Has vintage collection |
| david    | pass123  | 8,000,000 VND | Regular user |
| emma     | pass123  | 12,000,000 VND | Regular user |

## 📁 Project Structure

```
auction_app_official/
├── data/
│   ├── schema.sql              # Database schema
│   ├── data.sql                # Sample data with images
│   └── create_user.sql         # PostgreSQL user setup
├── src/
│   ├── server/                 # C server (TCP socket)
│   │   ├── server.c            # Main server
│   │   ├── db_adapter.c        # Database operations
│   │   ├── client_manager.c    # Client connections
│   │   ├── auction_timer.c     # Timer management
│   │   └── handler/            # Request handlers
│   │       ├── auth_service.c  # Login/Signup
│   │       ├── account_service.c # Account management
│   │       ├── in_service.c    # Join room, bid, chat
│   │       └── out_service.c   # Create room/item
│   ├── client/                 # CLI client
│   │   └── cli.c
│   ├── common/                 # Shared protocol
│   │   ├── protocol.h          # Protocol definitions
│   │   ├── protocol_types.h    # Message types
│   │   ├── protocol_payloads.h # Message structures
│   │   └── utils.c             # Utility functions
│   └── ui/                     # Qt GUI client
│       ├── main.cpp            # Entry point
│       ├── app_controller.cpp  # Main controller
│       ├── auth/               # Login/Signup windows
│       ├── home/               # Home window
│       ├── rooms/              # Rooms list window
│       ├── auction/            # Auction room windows
│       ├── account/            # Account management
│       ├── history/            # Auction history
│       ├── network/            # Network client
│       └── common/             # Shared UI components
├── Makefile                    # Build configuration
├── README.md                   # This file
├── QUICKSTART.md               # Quick start guide
├── IMPROVEMENTS.md             # Detailed improvements list
└── yêu cầu project.txt         # Original requirements

```

## 🎨 Screenshots & Features

### Login Window
- Modern minimalist design
- Username/password authentication
- Sign up for new users

### Home Window
- Welcome dashboard
- Quick stats
- Active auctions overview

### Rooms Window
- Grid layout with room cards
- Room information: name, status, participants, items
- Create new room (public/private)
- Join existing rooms

### Auction Room (Buyer View)
- **Item Display**: Image, name, description
- **Current Bid**: Real-time updates
- **Timer**: Countdown with 30s warning (black background)
- **Bidding**: Input field + Quick bid buttons (+50, +100, +250, +500, +1000)
- **Buy Now**: Instant purchase option
- **Activity Feed**: Bid history + Chat messages
- **Upcoming Items**: Queue of next items

### Auction Room (Seller View)
- Item queue management
- Add new items
- Start/Stop auction
- Monitor bids and activity
- Chat with buyers

### Account Window
- **Profile**: Username, email
- **Balance**: Current balance display
- **Banking**: Bank name, account number
- **Actions**:
  - Deposit funds
  - Redeem funds
  - Edit profile
  - Edit banking info
  - View auction history

## 🔧 Configuration

### Server Configuration
Edit `src/server/server.c`:
```c
#define PORT 8080
#define MAX_CLIENTS 100
```

### Database Configuration
Edit `src/server/db_adapter.c`:
```c
#define DB_HOST "localhost"
#define DB_PORT "5432"
#define DB_NAME "auction"
#define DB_USER "trung"
#define DB_PASS "123"
```

## 📊 Database Schema

### Main Tables
1. **users** - User accounts with balance and banking info
2. **auction_rooms** - Auction rooms (public/private)
3. **auction_items** - Items with images, prices, status
4. **bids** - Bid history
5. **user_rooms** - User participation (1 room per user)
6. **chat_messages** - In-room chat
7. **activity_logs** - All user actions
8. **notifications** - User notifications

## 🐛 Troubleshooting

### Server won't start
```bash
# Check if PostgreSQL is running
pg_isready

# Check if port 8080 is available
netstat -an | grep 8080

# View server logs
tail -f server.log
```

### GUI won't connect
- Ensure server is running
- Check firewall settings
- Verify server IP and port

### Images not loading
- Check internet connection
- Images are loaded from Unsplash
- Placeholder will show if loading fails

### Database errors
```bash
# Reset database
psql -U trung -d auction -f data/schema.sql
psql -U trung -d auction -f data/data.sql
```

## 📝 Development

### Adding New Features
1. Update protocol in `src/common/protocol.h`
2. Add handler in `src/server/handler/`
3. Update GUI in `src/ui/`
4. Test with CLI client

### Code Style
- C code: K&R style
- C++ code: Qt conventions
- Indentation: 4 spaces
- Comments: English or Vietnamese

## 🧪 Testing

### Manual Testing
1. Start server
2. Login with test accounts
3. Create rooms
4. Add items
5. Place bids
6. Test chat
7. Test deposit/redeem

### Load Testing
```bash
# Start multiple CLI clients
for i in {1..10}; do
    ./client &
done
```

## 📚 Documentation

- **QUICKSTART.md** - Quick start guide (5 minutes)
- **IMPROVEMENTS.md** - Detailed improvements and features
- **yêu cầu project.txt** - Original project requirements
- **Use Case Diagram** - Visual representation of features

## 🎯 Requirements Checklist

- [x] Giao diện đồ họa - Xử lý truyền dòng (1 điểm)
- [x] Cài đặt cơ chế vào/ra socket trên server (2 điểm)
- [x] Đăng ký và quản lý tài khoản (2 điểm)
- [x] Đăng nhập và quản lý phiên (2 điểm)
- [x] Kiểm soát quyền truy cập phòng đấu giá (1 điểm)
- [x] Tạo phòng đấu giá (1 điểm)
- [x] Liệt kê phòng đấu giá (1 điểm)
- [x] Tạo vật phẩm đấu giá (2 điểm)
- [x] Xóa vật phẩm trong phòng đấu giá (1 điểm)
- [x] Tham gia phòng đấu giá (2 điểm)
- [x] Tố giá (2 điểm)
- [x] Mua trực tiếp (1 điểm)
- [x] Ghi log hoạt động (1 điểm)
- [x] Gửi thông báo gần hết giờ + reset thời gian (2 điểm)
- [x] Giao diện đồ họa (3 điểm)

### Bonus Features
- [x] Chat trong phòng đấu giá
- [x] Deposit money
- [x] Redeem money
- [x] Banking information management

**Total: 26/26 điểm + Bonus**

## 🤝 Contributing

This is a student project for Network Programming course at HUST.

## 📄 License

Educational project - HUST Network Programming Course

## 👥 Authors

- Student project for Network Programming course
- Hanoi University of Science and Technology (HUST)

## 🎉 Acknowledgments

- Qt Framework for GUI
- PostgreSQL for database
- Unsplash for sample images
- HUST Network Programming course instructors

---

**For quick start, see [QUICKSTART.md](QUICKSTART.md)**

**For detailed improvements, see [IMPROVEMENTS.md](IMPROVEMENTS.md)**