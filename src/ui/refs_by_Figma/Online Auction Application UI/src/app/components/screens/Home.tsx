import React, { useState } from 'react';
import { SearchBar } from '../SearchBar';
import { ItemCard, AuctionItem } from '../ItemCard';
import { RoomCard, AuctionRoom } from '../RoomCard';

interface HomeProps {
  onJoinRoom: (roomId: string, isPrivate: boolean) => void;
}

const mockItems: AuctionItem[] = [
  {
    id: '1',
    name: 'Vintage Rolex Submariner',
    imageUrl: 'https://images.unsplash.com/photo-1680810897186-372717262131?crop=entropy&cs=tinysrgb&fit=max&fm=jpg&ixid=M3w3Nzg4Nzd8MHwxfHNlYXJjaHwxfHxsdXh1cnklMjB3YXRjaCUyMGF1Y3Rpb258ZW58MXx8fHwxNzY3Njk4NTMyfDA&ixlib=rb-4.1.0&q=80&w=1080',
    currentPrice: 8500,
    startingPrice: 5000,
    status: 'live',
    auctionTime: 'Ends in 2h 15m',
    roomId: 'room1',
    roomName: 'Luxury Watches Auction',
    isPrivate: false,
  },
  {
    id: '2',
    name: 'Leica M6 Film Camera',
    imageUrl: 'https://images.unsplash.com/photo-1601854266103-c1dd42130633?crop=entropy&cs=tinysrgb&fit=max&fm=jpg&ixid=M3w3Nzg4Nzd8MHwxfHNlYXJjaHwxfHx2aW50YWdlJTIwY2FtZXJhfGVufDF8fHx8MTc2NzY3NTU4Mnww&ixlib=rb-4.1.0&q=80&w=1080',
    currentPrice: 1200,
    startingPrice: 800,
    status: 'live',
    auctionTime: 'Ends in 45m',
    roomId: 'room2',
    roomName: 'Vintage Photography',
    isPrivate: true,
  },
  {
    id: '3',
    name: 'Abstract Modern Art',
    imageUrl: 'https://images.unsplash.com/flagged/photo-1572392640988-ba48d1a74457?crop=entropy&cs=tinysrgb&fit=max&fm=jpg&ixid=M3w3Nzg4Nzd8MHwxfHNlYXJjaHwxfHxhcnQlMjBwYWludGluZ3xlbnwxfHx8fDE3Njc1OTc5MDJ8MA&ixlib=rb-4.1.0&q=80&w=1080',
    currentPrice: 3200,
    startingPrice: 2000,
    status: 'upcoming',
    auctionTime: 'Starts in 3h',
    roomId: 'room3',
    roomName: 'Contemporary Art',
    isPrivate: false,
  },
  {
    id: '4',
    name: 'Victorian Oak Armchair',
    imageUrl: 'https://images.unsplash.com/photo-1544691560-fc2053d97726?crop=entropy&cs=tinysrgb&fit=max&fm=jpg&ixid=M3w3Nzg4Nzd8MHwxfHNlYXJjaHwxfHxhbnRpcXVlJTIwZnVybml0dXJlfGVufDF8fHx8MTc2NzYxNzE5OHww&ixlib=rb-4.1.0&q=80&w=1080',
    currentPrice: 1800,
    startingPrice: 1500,
    status: 'live',
    auctionTime: 'Ends in 1h 30m',
    roomId: 'room4',
    roomName: 'Antique Furniture',
    isPrivate: false,
  },
  {
    id: '5',
    name: 'Diamond Tennis Bracelet',
    imageUrl: 'https://images.unsplash.com/photo-1481980235850-66e47651e431?crop=entropy&cs=tinysrgb&fit=max&fm=jpg&ixid=M3w3Nzg4Nzd8MHwxfHNlYXJjaHwxfHxkaWFtb25kJTIwamV3ZWxyeXxlbnwxfHx8fDE3Njc2OTc4Njl8MA&ixlib=rb-4.1.0&q=80&w=1080',
    currentPrice: 12000,
    startingPrice: 10000,
    status: 'upcoming',
    auctionTime: 'Starts tomorrow',
    roomId: 'room5',
    roomName: 'Fine Jewelry',
    isPrivate: true,
  },
  {
    id: '6',
    name: '1967 Porsche 911',
    imageUrl: 'https://images.unsplash.com/photo-1587750059638-e7e8c43b99fc?crop=entropy&cs=tinysrgb&fit=max&fm=jpg&ixid=M3w3Nzg4Nzd8MHwxfHNlYXJjaHwxfHxjbGFzc2ljJTIwY2FyfGVufDF8fHx8MTc2NzYyMDQ4NXww&ixlib=rb-4.1.0&q=80&w=1080',
    currentPrice: 185000,
    startingPrice: 150000,
    status: 'ended',
    auctionTime: 'Ended 2h ago',
    roomId: 'room6',
    roomName: 'Classic Cars',
    isPrivate: false,
  },
];

const mockRooms: AuctionRoom[] = [
  {
    id: 'room1',
    name: 'Luxury Watches Auction',
    owner: 'John Smith',
    participants: 24,
    itemCount: 8,
    status: 'live',
    isPrivate: false,
  },
  {
    id: 'room2',
    name: 'Vintage Photography',
    owner: 'Sarah Chen',
    participants: 12,
    itemCount: 5,
    status: 'live',
    isPrivate: true,
  },
  {
    id: 'room3',
    name: 'Contemporary Art',
    owner: 'Michael Brown',
    participants: 31,
    itemCount: 12,
    status: 'upcoming',
    isPrivate: false,
  },
  {
    id: 'room4',
    name: 'Antique Furniture',
    owner: 'Emma Wilson',
    participants: 18,
    itemCount: 6,
    status: 'live',
    isPrivate: false,
  },
];

export function Home({ onJoinRoom }: HomeProps) {
  const [filteredItems, setFilteredItems] = useState(mockItems);
  const [filteredRooms, setFilteredRooms] = useState(mockRooms);
  const [searchMode, setSearchMode] = useState<'items' | 'rooms'>('items');
  
  const handleSearch = (query: string, mode: 'items' | 'rooms', filters?: any) => {
    setSearchMode(mode);
    
    if (mode === 'items') {
      let results = mockItems;
      
      // Filter by search query
      if (query) {
        results = results.filter(item =>
          item.name.toLowerCase().includes(query.toLowerCase()) ||
          item.roomName.toLowerCase().includes(query.toLowerCase())
        );
      }
      
      // Apply filters
      if (filters?.auctionTime.length > 0) {
        results = results.filter(item => filters.auctionTime.includes(item.status));
      }
      
      if (filters?.roomStatus.length > 0) {
        results = results.filter(item => {
          if (filters.roomStatus.includes('public') && !item.isPrivate) return true;
          if (filters.roomStatus.includes('private') && item.isPrivate) return true;
          return false;
        });
      }
      
      setFilteredItems(results);
    } else {
      let results = mockRooms;
      
      // Filter by search query
      if (query) {
        results = results.filter(room =>
          room.name.toLowerCase().includes(query.toLowerCase()) ||
          room.owner.toLowerCase().includes(query.toLowerCase())
        );
      }
      
      // Apply filters
      if (filters?.auctionTime.length > 0) {
        results = results.filter(room => filters.auctionTime.includes(room.status));
      }
      
      if (filters?.roomStatus.length > 0) {
        results = results.filter(room => {
          if (filters.roomStatus.includes('public') && !room.isPrivate) return true;
          if (filters.roomStatus.includes('private') && room.isPrivate) return true;
          return false;
        });
      }
      
      setFilteredRooms(results);
    }
  };
  
  return (
    <div className="max-w-7xl mx-auto px-6 py-8">
      {/* Search Section */}
      <div className="mb-12 bg-white border border-gray-300 p-8">
        <SearchBar onSearch={handleSearch} />
      </div>
      
      {/* Results Section */}
      {searchMode === 'items' ? (
        <div>
          <div className="flex items-center justify-between mb-6">
            <h2>Auction Items</h2>
            <span className="text-sm text-gray-600">{filteredItems.length} items</span>
          </div>
          
          <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-6">
            {filteredItems.map(item => (
              <ItemCard
                key={item.id}
                item={item}
                onJoinRoom={onJoinRoom}
              />
            ))}
          </div>
          
          {filteredItems.length === 0 && (
            <div className="text-center py-12 text-gray-500">
              No items found matching your search criteria
            </div>
          )}
        </div>
      ) : (
        <div>
          <div className="flex items-center justify-between mb-6">
            <h2>Auction Rooms</h2>
            <span className="text-sm text-gray-600">{filteredRooms.length} rooms</span>
          </div>
          
          <div className="grid grid-cols-1 md:grid-cols-2 gap-6">
            {filteredRooms.map(room => (
              <RoomCard
                key={room.id}
                room={room}
                onJoinRoom={onJoinRoom}
              />
            ))}
          </div>
          
          {filteredRooms.length === 0 && (
            <div className="text-center py-12 text-gray-500">
              No rooms found matching your search criteria
            </div>
          )}
        </div>
      )}
    </div>
  );
}