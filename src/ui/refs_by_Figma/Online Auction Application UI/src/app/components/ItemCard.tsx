import React from 'react';
import { Clock, Lock } from 'lucide-react';
import { Button } from './Button';

export interface AuctionItem {
  id: string;
  name: string;
  imageUrl: string;
  currentPrice: number;
  startingPrice: number;
  status: 'upcoming' | 'live' | 'ended';
  auctionTime: string;
  roomId: string;
  roomName: string;
  isPrivate: boolean;
}

interface ItemCardProps {
  item: AuctionItem;
  onJoinRoom: (roomId: string, isPrivate: boolean) => void;
}

export function ItemCard({ item, onJoinRoom }: ItemCardProps) {
  const statusColors = {
    upcoming: 'bg-gray-200 text-gray-700',
    live: 'bg-black text-white',
    ended: 'bg-gray-400 text-white',
  };
  
  return (
    <div className="border border-gray-300 bg-white hover:border-black transition-colors group">
      {/* Image */}
      <div className="relative aspect-[4/3] bg-gray-100 overflow-hidden">
        <img
          src={item.imageUrl}
          alt={item.name}
          className="w-full h-full object-cover"
        />
        {item.isPrivate && (
          <div className="absolute top-2 right-2 bg-black text-white px-2 py-1 text-xs flex items-center gap-1">
            <Lock size={12} />
            Private
          </div>
        )}
        {!item.isPrivate && (
          <div className="absolute top-2 right-2 bg-white text-black border border-gray-300 px-2 py-1 text-xs">
            Public
          </div>
        )}
      </div>
      
      {/* Content */}
      <div className="p-4">
        <h3 className="mb-2 line-clamp-1">{item.name}</h3>
        
        <div className="space-y-2 mb-4">
          <div className="flex items-center justify-between text-sm">
            <span className="text-gray-600">Current Price</span>
            <span className="font-medium">${item.currentPrice.toLocaleString()}</span>
          </div>
          
          <div className="flex items-center gap-2 text-sm text-gray-600">
            <Clock size={14} />
            <span>{item.auctionTime}</span>
          </div>
        </div>
        
        <div className="flex items-center gap-2">
          <span className={`px-2 py-1 text-xs ${statusColors[item.status]}`}>
            {item.status.charAt(0).toUpperCase() + item.status.slice(1)}
          </span>
          <span className="text-xs text-gray-500 flex-1 truncate">{item.roomName}</span>
        </div>
        
        <Button
          variant="outline"
          className="w-full mt-4"
          onClick={() => onJoinRoom(item.roomId, item.isPrivate)}
        >
          Join Room
        </Button>
      </div>
    </div>
  );
}
