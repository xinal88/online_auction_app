# Getting Started with Auction Application

## Quick Start

1. The application starts at the **Login** screen
2. Enter any email and password to login (mock authentication)
3. Alternatively, click "Sign Up" to create a new account

## Demo Credentials

You can use any email/password combination. For testing:
- Email: demo@auction.com
- Password: demo123

## Navigation Flow

### After Login
You'll land on the **Home** screen with:
- Advanced search functionality (Items or Rooms)
- Grid of auction items with live data
- Filter by auction time and room status

### Main Navigation Tabs
- **Home**: Browse and search auction items/rooms
- **Rooms**: Manage your created auction rooms
- **Account**: View balance, deposit/redeem funds, access history

### User Dropdown (top-right)
- **Profile**: Go to Account page
- **Logout**: Return to login screen

## Key Features to Test

### 1. Advanced Search
- Switch between "Search by Items" and "Search by Rooms"
- Click "Advanced" to open filter panel
- Select filters (Upcoming/Live/Ended, Public/Private)
- Search updates results in real-time

### 2. Join an Auction Room
- Click "Join Room" on any item card
- For private rooms, you'll be prompted for a password
- Enter the buyer view with live auction interface

### 3. Auction Room (Buyer View)
- **Left panel**: See upcoming items in queue
- **Center panel**: Current item with countdown timer
  - Place a bid (must be higher than current)
  - Use "Buy Now" to instantly win
  - Timer resets to 30s if bid placed in last 30 seconds
- **Right panel**: Chat and activity feed
  - Send messages
  - View system notifications

### 4. Create Your Own Room
- Go to "Rooms" tab
- Click "Create Room"
- Name your room and toggle public/private
- Add items with pricing and duration
- Click "Start Auction" when ready

### 5. Auction Room (Seller View)
- Manage your auction items queue
- Add new items with "Add Item" button
- Set starting price, buy-now price, duration
- Remove items before auction starts
- Toggle room privacy settings
- Start/pause auction

### 6. Account Management
- View your balance (default: $10,000)
- Click "Deposit" to add funds
- Click "Redeem" to withdraw funds
- Edit profile and banking information
- Click "View History" for activity log

### 7. Activity History
- Filter by: All, Bids, Rooms, Deposits, Redeems
- See all your auction activities
- Transaction amounts and timestamps
- Color-coded activity types

## UI/UX Features

### Design Elements
- **Minimalist black and white** color scheme
- **Professional typography** with Inter font
- **Zero border radius** for sharp, clean edges
- **Generous whitespace** for clarity
- **Subtle hover states** on interactive elements

### Status Indicators
- **Live auctions**: Black badge
- **Upcoming**: Gray badge
- **Ended**: Gray badge (darker)
- **Private rooms**: Lock icon with black badge
- **Public rooms**: White badge with border

### Real-time Elements
- Countdown timer in auction room
- Timer turns black background when < 30 seconds
- Automatic timer reset on last-minute bids
- Live chat and notification feed
- System messages for all auction events

## Mock Data

The application includes:
- 6 sample auction items with real images
- 4 sample auction rooms
- Sample activity history
- Mock user profiles

## Screens Overview

1. **Login** - Clean authentication
2. **Sign Up** - Extended form with banking info
3. **Home** - Search + item/room browsing
4. **My Rooms** - Room management
5. **Account** - Financial management
6. **History** - Activity timeline
7. **Room Seller** - Auction control panel
8. **Room Buyer** - Live bidding interface

## Technical Notes

- Built with React 18.3.1 and TypeScript
- Tailwind CSS v4 for styling
- Lucide React for icons
- Mock authentication (no backend required)
- Local state management with React hooks
- Responsive grid layouts
- Client-side search and filtering

## For Presentation

This application is designed for:
- Academic project demonstrations
- Portfolio showcases
- UX/UI design presentations
- Prototype testing with stakeholders
- Foundation for production auction platform

The minimalist design ensures focus on functionality and user experience rather than visual decoration.

## Tips for Testing

1. **Test the search**: Try filtering by different combinations
2. **Join multiple rooms**: Experience different auction states
3. **Test bidding**: Place bids and watch timer reset
4. **Try Buy Now**: See instant auction completion
5. **Create a room**: Add items and start your own auction
6. **Check history**: See how activities are logged
7. **Test deposits**: Add and remove funds from account
8. **Navigate freely**: All navigation is state-based (no page reloads)

Enjoy exploring the Auction Application!
