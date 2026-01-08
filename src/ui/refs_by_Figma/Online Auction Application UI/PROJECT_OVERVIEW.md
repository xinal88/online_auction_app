# Online Auction Application - Project Overview

## Design System

This application follows a strict minimalist design philosophy:

- **Color Palette**: Black, white, and grayscale only
- **Typography**: Inter font family with professional weights
- **Layout**: Clean grid system with generous whitespace
- **UI Feeling**: Calm, serious, trustworthy (financial dashboard aesthetic)
- **Border Radius**: Zero (sharp corners for professional look)
- **Icons**: Simple line icons from Lucide React

## Application Structure

### Authentication Screens

1. **Login** (`/src/app/components/screens/Login.tsx`)
   - Clean centered card layout
   - Email and password fields
   - Link to sign up

2. **Sign Up** (`/src/app/components/screens/SignUp.tsx`)
   - Extended form with banking information
   - Username, email, password, confirm password
   - Bank account and bank name fields

### Main Application Screens

3. **Home/Dashboard** (`/src/app/components/screens/Home.tsx`)
   - **Primary Search Bar** with mode switching (Items/Rooms)
   - **Advanced Search Panel** with filters:
     - Auction time (Upcoming, Live, Ended)
     - Room status (Public, Private)
   - Grid view of auction items or rooms
   - Each item card shows:
     - Image with public/private badge
     - Current price
     - Auction time
     - Status badge
     - Join Room button

4. **My Rooms** (`/src/app/components/screens/MyRooms.tsx`)
   - List of user-created auction rooms
   - Create Room button with modal
   - Public/Private room toggle
   - Room cards with participant count and item count

5. **Account** (`/src/app/components/screens/Account.tsx`)
   - **Account Balance** prominently displayed
   - Deposit and Redeem modals
   - Profile information section
   - Banking information section
   - Link to History

6. **History** (`/src/app/components/screens/History.tsx`)
   - Activity timeline with filters
   - Shows: Bids, Joins, Deposits, Redeems, Wins, Losses
   - Transaction amounts displayed
   - Timestamp for each activity

### Auction Room Screens

7. **Room Seller View** (`/src/app/components/screens/RoomSeller.tsx`)
   - Management dashboard for room creator
   - Auction item queue (ordered list)
   - Add item form with:
     - Item name, description
     - Starting price, buy-now price
     - Auction duration
   - Start/Pause auction controls
   - Public/Private room toggle
   - Remove item functionality

8. **Room Buyer View** (`/src/app/components/screens/RoomBuyer.tsx`)
   - **Three-column layout:**
     
     **Left Column (25%)**: Upcoming Items Queue
     - Sequential list of items
     - Position numbers
     
     **Center Column (50%)**: Main Auction Area
     - Countdown timer (highlights when < 30 seconds)
     - Item image and description
     - Current bid (large, prominent)
     - Bid input field
     - Place Bid button
     - Buy Now button (if available)
     - Timer resets to 30s on new bid in last 30s
     
     **Right Column (25%)**: Chat & Notifications
     - Real-time activity feed
     - System notifications (bids, warnings, results)
     - User chat messages
     - Message input

## Reusable Components

- **Navigation** (`/src/app/components/Navigation.tsx`)
  - Top navigation bar
  - Tabs: Home, Rooms, Account
  - User dropdown with Profile and Logout

- **SearchBar** (`/src/app/components/SearchBar.tsx`)
  - Mode tabs (Items/Rooms)
  - Advanced search toggle
  - Filter panel with checkboxes

- **ItemCard** (`/src/app/components/ItemCard.tsx`)
  - Item image with badge
  - Price and time display
  - Status indicator
  - Join Room CTA

- **RoomCard** (`/src/app/components/RoomCard.tsx`)
  - Room information
  - Participant/item counts
  - Join or Manage button

- **Button** (`/src/app/components/Button.tsx`)
  - Variants: primary, secondary, outline, ghost
  - Sizes: sm, md, lg

- **Input** (`/src/app/components/Input.tsx`)
  - Label support
  - Error state
  - Consistent styling

## Key Features Implemented

### Real-time Auction Simulation
- Countdown timer with React hooks
- Timer reset logic (30-second rule)
- Live bid updates in chat
- Buy-now instant completion

### Role-based Views
- Seller dashboard for auction management
- Buyer interface for bidding
- Conditional navigation based on user role

### Advanced Search
- Dual-mode search (Items vs Rooms)
- Expandable filter panel
- Multi-select filters
- Active filter indicators

### Financial Management
- Account balance display
- Deposit/Redeem modals
- Transaction history
- Activity tracking

### Room Management
- Public/Private room creation
- Password protection for private rooms
- Item queue management
- Auction start/pause controls

## Technical Stack

- **React 18.3.1** with TypeScript
- **Tailwind CSS v4** for styling
- **Lucide React** for icons
- **Mock Data** for demonstration
- **State Management** via React hooks

## Mock Data & Simulation

The application uses mock data to demonstrate functionality:
- Pre-populated auction items with Unsplash images
- Simulated auction rooms
- Mock user authentication
- Client-side state for bids and timers
- Activity history with sample transactions

## Production Considerations

For production deployment, replace with:
- Real authentication system (JWT, OAuth)
- WebSocket connection for real-time updates
- Backend API for data persistence
- Payment gateway integration
- Image upload functionality
- Email notifications
- Admin panel for moderation

## Design Philosophy

This UI is designed for:
- **Academic projects** requiring professional presentation
- **Portfolio demonstrations** of UX/UI skills
- **Prototype presentations** to stakeholders
- **Foundation** for real auction platform development

The minimalist black-and-white aesthetic ensures:
- Universal accessibility
- Professional credibility
- Focus on functionality over decoration
- Easy adaptation to brand colors
- Print-friendly documentation
