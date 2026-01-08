import React, { useState } from 'react';
import { Plus } from 'lucide-react';
import { Button } from '../Button';
import { Input } from '../Input';
import { RoomCard, AuctionRoom } from '../RoomCard';

interface MyRoomsProps {
  userId: string;
  onManageRoom: (roomId: string) => void;
  onJoinRoom: (roomId: string, isPrivate: boolean) => void;
}

const mockUserRooms: AuctionRoom[] = [
  {
    id: 'userroom1',
    name: 'My Collectibles Auction',
    owner: 'You',
    participants: 15,
    itemCount: 4,
    status: 'live',
    isPrivate: false,
  },
  {
    id: 'userroom2',
    name: 'Private Estate Sale',
    owner: 'You',
    participants: 8,
    itemCount: 7,
    status: 'upcoming',
    isPrivate: true,
  },
];

export function MyRooms({ userId, onManageRoom, onJoinRoom }: MyRoomsProps) {
  const [rooms, setRooms] = useState(mockUserRooms);
  const [showCreateModal, setShowCreateModal] = useState(false);
  const [formData, setFormData] = useState({
    name: '',
    isPrivate: false,
    password: '',
  });
  
  const handleCreate = (e: React.FormEvent) => {
    e.preventDefault();
    const newRoom: AuctionRoom = {
      id: `room${Date.now()}`,
      name: formData.name,
      owner: 'You',
      participants: 0,
      itemCount: 0,
      status: 'upcoming',
      isPrivate: formData.isPrivate,
    };
    setRooms([...rooms, newRoom]);
    setShowCreateModal(false);
    setFormData({ name: '', isPrivate: false, password: '' });
  };
  
  return (
    <div className="max-w-7xl mx-auto px-6 py-8">
      <div className="flex items-center justify-between mb-8">
        <div>
          <h1 className="mb-2">My Rooms</h1>
          <p className="text-gray-600">Manage your auction rooms</p>
        </div>
        
        <Button onClick={() => setShowCreateModal(true)}>
          <Plus size={18} className="mr-2" />
          Create Room
        </Button>
      </div>
      
      {/* Rooms Grid */}
      <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-3 gap-6">
        {rooms.map(room => (
          <RoomCard
            key={room.id}
            room={room}
            onJoinRoom={onJoinRoom}
            onManageRoom={onManageRoom}
            isOwner={true}
          />
        ))}
      </div>
      
      {rooms.length === 0 && (
        <div className="text-center py-16 text-gray-500">
          You haven't created any rooms yet
        </div>
      )}
      
      {/* Create Room Modal */}
      {showCreateModal && (
        <div className="fixed inset-0 bg-black bg-opacity-50 flex items-center justify-center z-50 p-4">
          <div className="bg-white border border-gray-300 max-w-md w-full p-6">
            <h2 className="mb-6">Create New Room</h2>
            
            <form onSubmit={handleCreate} className="space-y-5">
              <Input
                label="Room Name"
                value={formData.name}
                onChange={(e) => setFormData({ ...formData, name: e.target.value })}
                placeholder="Enter room name"
                required
              />
              
              <div className="flex flex-col gap-2">
                <label className="flex items-center gap-2 cursor-pointer">
                  <input
                    type="checkbox"
                    checked={formData.isPrivate}
                    onChange={(e) => setFormData({ ...formData, isPrivate: e.target.checked })}
                    className="w-4 h-4 accent-black"
                  />
                  <span className="text-sm">Make this room private</span>
                </label>
              </div>
              
              {formData.isPrivate && (
                <Input
                  label="Room Password"
                  type="password"
                  value={formData.password}
                  onChange={(e) => setFormData({ ...formData, password: e.target.value })}
                  placeholder="Set a password"
                  required={formData.isPrivate}
                />
              )}
              
              <div className="flex gap-3 pt-4">
                <Button
                  type="button"
                  variant="outline"
                  className="flex-1"
                  onClick={() => setShowCreateModal(false)}
                >
                  Cancel
                </Button>
                <Button type="submit" className="flex-1">
                  Create
                </Button>
              </div>
            </form>
          </div>
        </div>
      )}
    </div>
  );
}
