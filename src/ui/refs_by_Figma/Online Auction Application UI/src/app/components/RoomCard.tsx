import React from 'react';
import { Users, Lock } from 'lucide-react';
import { Button } from './Button';

export interface AuctionRoom {
  id: string;
  name: string;
  owner: string;
  participants: number;
  itemCount: number;
  status: 'upcoming' | 'live' | 'ended';
  isPrivate: boolean;
}

interface RoomCardProps {
  room: AuctionRoom;
  onJoinRoom: (roomId: string, isPrivate: boolean) => void;
  onManageRoom?: (roomId: string) => void;
  isOwner?: boolean;
}

export function RoomCard({ room, onJoinRoom, onManageRoom, isOwner }: RoomCardProps) {
  const statusColors = {
    upcoming: 'bg-gray-200 text-gray-700',
    live: 'bg-black text-white',
    ended: 'bg-gray-400 text-white',
  };
  
  return (
    <div className="border border-gray-300 bg-white hover:border-black transition-colors p-5">
      <div className="flex items-start justify-between mb-4">
        <div className="flex-1">
          <h3 className="mb-1">{room.name}</h3>
          <p className="text-sm text-gray-600">by {room.owner}</p>
        </div>
        
        <div className="flex items-center gap-2">
          <span className={`px-2 py-1 text-xs ${statusColors[room.status]}`}>
            {room.status.charAt(0).toUpperCase() + room.status.slice(1)}
          </span>
          {room.isPrivate ? (
            <div className="bg-black text-white px-2 py-1 text-xs flex items-center gap-1">
              <Lock size={12} />
              Private
            </div>
          ) : (
            <div className="bg-white text-black border border-gray-300 px-2 py-1 text-xs">
              Public
            </div>
          )}
        </div>
      </div>
      
      <div className="grid grid-cols-2 gap-4 mb-4">
        <div>
          <p className="text-xs text-gray-600 mb-1">Participants</p>
          <div className="flex items-center gap-1">
            <Users size={14} />
            <span className="text-sm">{room.participants}</span>
          </div>
        </div>
        
        <div>
          <p className="text-xs text-gray-600 mb-1">Items</p>
          <span className="text-sm">{room.itemCount}</span>
        </div>
      </div>
      
      {isOwner && onManageRoom ? (
        <Button
          variant="primary"
          className="w-full"
          onClick={() => onManageRoom(room.id)}
        >
          Manage Room
        </Button>
      ) : (
        <Button
          variant="outline"
          className="w-full"
          onClick={() => onJoinRoom(room.id, room.isPrivate)}
        >
          Join Room
        </Button>
      )}
    </div>
  );
}
