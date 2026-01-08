import React, { useState } from 'react';
import { Plus, Trash, Play, Pause, Lock } from 'lucide-react';
import { Button } from '../Button';
import { Input } from '../Input';

interface RoomSellerProps {
  roomId: string;
  onBack: () => void;
}

interface AuctionItemData {
  id: string;
  name: string;
  description: string;
  startingPrice: number;
  buyNowPrice?: number;
  duration: number;
  status: 'pending' | 'active' | 'completed';
}

export function RoomSeller({ roomId, onBack }: RoomSellerProps) {
  const [roomName] = useState('My Collectibles Auction');
  const [isPrivate, setIsPrivate] = useState(false);
  const [items, setItems] = useState<AuctionItemData[]>([
    {
      id: '1',
      name: 'Vintage Watch',
      description: 'Classic timepiece from 1960s',
      startingPrice: 500,
      buyNowPrice: 1000,
      duration: 300,
      status: 'pending',
    },
  ]);
  const [showAddModal, setShowAddModal] = useState(false);
  const [auctionActive, setAuctionActive] = useState(false);
  const [formData, setFormData] = useState({
    name: '',
    description: '',
    startingPrice: '',
    buyNowPrice: '',
    duration: '300',
  });
  
  const handleAddItem = (e: React.FormEvent) => {
    e.preventDefault();
    const newItem: AuctionItemData = {
      id: Date.now().toString(),
      name: formData.name,
      description: formData.description,
      startingPrice: parseFloat(formData.startingPrice),
      buyNowPrice: formData.buyNowPrice ? parseFloat(formData.buyNowPrice) : undefined,
      duration: parseInt(formData.duration),
      status: 'pending',
    };
    setItems([...items, newItem]);
    setShowAddModal(false);
    setFormData({
      name: '',
      description: '',
      startingPrice: '',
      buyNowPrice: '',
      duration: '300',
    });
  };
  
  const handleRemoveItem = (itemId: string) => {
    setItems(items.filter(item => item.id !== itemId));
  };
  
  const handleStartAuction = () => {
    if (items.length > 0) {
      setAuctionActive(true);
      // In a real app, this would trigger the first auction
    }
  };
  
  return (
    <div className="max-w-7xl mx-auto px-6 py-8">
      {/* Header */}
      <div className="mb-8">
        <button
          onClick={onBack}
          className="text-sm text-gray-600 hover:text-black mb-4"
        >
          ← Back to Rooms
        </button>
        
        <div className="flex items-center justify-between">
          <div>
            <h1 className="mb-2">{roomName}</h1>
            <p className="text-gray-600">Seller Dashboard</p>
          </div>
          
          <div className="flex items-center gap-3">
            <label className="flex items-center gap-2 cursor-pointer px-4 py-2 border border-gray-300 bg-white hover:bg-gray-100 transition-colors">
              <Lock size={16} />
              <input
                type="checkbox"
                checked={isPrivate}
                onChange={(e) => setIsPrivate(e.target.checked)}
                className="w-4 h-4 accent-black"
              />
              <span className="text-sm">Private Room</span>
            </label>
            
            {!auctionActive ? (
              <Button onClick={handleStartAuction} disabled={items.length === 0}>
                <Play size={18} className="mr-2" />
                Start Auction
              </Button>
            ) : (
              <Button onClick={() => setAuctionActive(false)} variant="outline">
                <Pause size={18} className="mr-2" />
                Pause Auction
              </Button>
            )}
          </div>
        </div>
      </div>
      
      {/* Status Bar */}
      <div className="grid grid-cols-3 gap-6 mb-8">
        <div className="border border-gray-300 bg-white p-5">
          <p className="text-sm text-gray-600 mb-1">Total Items</p>
          <p className="text-2xl">{items.length}</p>
        </div>
        
        <div className="border border-gray-300 bg-white p-5">
          <p className="text-sm text-gray-600 mb-1">Pending Items</p>
          <p className="text-2xl">{items.filter(i => i.status === 'pending').length}</p>
        </div>
        
        <div className="border border-gray-300 bg-white p-5">
          <p className="text-sm text-gray-600 mb-1">Status</p>
          <p className="text-2xl">{auctionActive ? 'Active' : 'Idle'}</p>
        </div>
      </div>
      
      {/* Items Queue */}
      <div className="border border-gray-300 bg-white">
        <div className="p-6 border-b border-gray-300 flex items-center justify-between">
          <h2>Auction Items Queue</h2>
          <Button onClick={() => setShowAddModal(true)}>
            <Plus size={18} className="mr-2" />
            Add Item
          </Button>
        </div>
        
        <div className="divide-y divide-gray-300">
          {items.map((item, index) => (
            <div key={item.id} className="p-6 hover:bg-gray-50 transition-colors">
              <div className="flex items-start justify-between">
                <div className="flex-1">
                  <div className="flex items-center gap-3 mb-2">
                    <span className="text-sm text-gray-500">#{index + 1}</span>
                    <h3>{item.name}</h3>
                    <span className={`px-2 py-1 text-xs ${
                      item.status === 'pending' ? 'bg-gray-200 text-gray-700' :
                      item.status === 'active' ? 'bg-black text-white' :
                      'bg-gray-400 text-white'
                    }`}>
                      {item.status.charAt(0).toUpperCase() + item.status.slice(1)}
                    </span>
                  </div>
                  
                  <p className="text-sm text-gray-600 mb-3">{item.description}</p>
                  
                  <div className="grid grid-cols-3 gap-6 text-sm">
                    <div>
                      <span className="text-gray-600">Starting Price: </span>
                      <span>${item.startingPrice}</span>
                    </div>
                    {item.buyNowPrice && (
                      <div>
                        <span className="text-gray-600">Buy Now: </span>
                        <span>${item.buyNowPrice}</span>
                      </div>
                    )}
                    <div>
                      <span className="text-gray-600">Duration: </span>
                      <span>{item.duration}s</span>
                    </div>
                  </div>
                </div>
                
                <button
                  onClick={() => handleRemoveItem(item.id)}
                  className="p-2 hover:bg-gray-200 transition-colors"
                  disabled={item.status !== 'pending'}
                >
                  <Trash size={18} className={item.status !== 'pending' ? 'text-gray-400' : ''} />
                </button>
              </div>
            </div>
          ))}
          
          {items.length === 0 && (
            <div className="p-12 text-center text-gray-500">
              No items added yet. Click "Add Item" to start.
            </div>
          )}
        </div>
      </div>
      
      {/* Add Item Modal */}
      {showAddModal && (
        <div className="fixed inset-0 bg-black bg-opacity-50 flex items-center justify-center z-50 p-4">
          <div className="bg-white border border-gray-300 max-w-lg w-full p-6 max-h-[90vh] overflow-y-auto">
            <h2 className="mb-6">Add Auction Item</h2>
            
            <form onSubmit={handleAddItem} className="space-y-5">
              <Input
                label="Item Name"
                value={formData.name}
                onChange={(e) => setFormData({ ...formData, name: e.target.value })}
                placeholder="Enter item name"
                required
              />
              
              <div className="flex flex-col gap-1.5">
                <label className="text-sm text-gray-700">Description</label>
                <textarea
                  value={formData.description}
                  onChange={(e) => setFormData({ ...formData, description: e.target.value })}
                  placeholder="Enter item description"
                  rows={3}
                  className="px-4 py-2 border border-gray-300 bg-white focus:outline-none focus:border-black transition-colors resize-none"
                  required
                />
              </div>
              
              <Input
                label="Starting Price ($)"
                type="number"
                value={formData.startingPrice}
                onChange={(e) => setFormData({ ...formData, startingPrice: e.target.value })}
                placeholder="0.00"
                min="0"
                step="0.01"
                required
              />
              
              <Input
                label="Buy Now Price ($) - Optional"
                type="number"
                value={formData.buyNowPrice}
                onChange={(e) => setFormData({ ...formData, buyNowPrice: e.target.value })}
                placeholder="0.00"
                min="0"
                step="0.01"
              />
              
              <Input
                label="Auction Duration (seconds)"
                type="number"
                value={formData.duration}
                onChange={(e) => setFormData({ ...formData, duration: e.target.value })}
                placeholder="300"
                min="30"
                required
              />
              
              <div className="flex gap-3 pt-4">
                <Button
                  type="button"
                  variant="outline"
                  className="flex-1"
                  onClick={() => setShowAddModal(false)}
                >
                  Cancel
                </Button>
                <Button type="submit" className="flex-1">
                  Add Item
                </Button>
              </div>
            </form>
          </div>
        </div>
      )}
    </div>
  );
}
