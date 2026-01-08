import React, { useState, useEffect } from 'react';
import { Clock, DollarSign, Send, MessageCircle } from 'lucide-react';
import { Button } from '../Button';
import { Input } from '../Input';

interface RoomBuyerProps {
  roomId: string;
  onBack: () => void;
}

interface AuctionItemDisplay {
  id: string;
  name: string;
  imageUrl: string;
  description: string;
  currentBid: number;
  buyNowPrice?: number;
  highestBidder?: string;
}

interface ChatMessage {
  id: string;
  user: string;
  message: string;
  type: 'chat' | 'system';
  timestamp: string;
}

export function RoomBuyer({ roomId, onBack }: RoomBuyerProps) {
  const [roomName] = useState('Luxury Watches Auction');
  const [timeLeft, setTimeLeft] = useState(135); // 2:15 in seconds
  const [bidAmount, setBidAmount] = useState('');
  const [currentItem] = useState<AuctionItemDisplay>({
    id: '1',
    name: 'Vintage Rolex Submariner',
    imageUrl: 'https://images.unsplash.com/photo-1680810897186-372717262131?crop=entropy&cs=tinysrgb&fit=max&fm=jpg&ixid=M3w3Nzg4Nzd8MHwxfHNlYXJjaHwxfHxsdXh1cnklMjB3YXRjaCUyMGF1Y3Rpb258ZW58MXx8fHwxNzY3Njk4NTMyfDA&ixlib=rb-4.1.0&q=80&w=1080',
    description: 'Classic Rolex Submariner from 1968 in excellent condition. Includes original box and papers.',
    currentBid: 8500,
    buyNowPrice: 12000,
    highestBidder: 'user123',
  });
  
  const [upcomingItems] = useState([
    { id: '2', name: 'Omega Speedmaster Professional', position: 2 },
    { id: '3', name: 'Patek Philippe Calatrava', position: 3 },
    { id: '4', name: 'Tag Heuer Monaco', position: 4 },
  ]);
  
  const [messages, setMessages] = useState<ChatMessage[]>([
    {
      id: '1',
      user: 'System',
      message: 'Auction started for Vintage Rolex Submariner',
      type: 'system',
      timestamp: '14:15',
    },
    {
      id: '2',
      user: 'user123',
      message: 'Beautiful piece!',
      type: 'chat',
      timestamp: '14:16',
    },
    {
      id: '3',
      user: 'System',
      message: 'New bid: $8,500 by user123',
      type: 'system',
      timestamp: '14:30',
    },
  ]);
  
  const [chatInput, setChatInput] = useState('');
  
  // Countdown timer
  useEffect(() => {
    const timer = setInterval(() => {
      setTimeLeft(prev => {
        if (prev <= 0) {
          clearInterval(timer);
          return 0;
        }
        return prev - 1;
      });
    }, 1000);
    
    return () => clearInterval(timer);
  }, []);
  
  const formatTime = (seconds: number) => {
    const mins = Math.floor(seconds / 60);
    const secs = seconds % 60;
    return `${mins}:${secs.toString().padStart(2, '0')}`;
  };
  
  const handlePlaceBid = () => {
    const bid = parseFloat(bidAmount);
    if (bid > currentItem.currentBid) {
      const newMessage: ChatMessage = {
        id: Date.now().toString(),
        user: 'System',
        message: `New bid: $${bid.toLocaleString()} by You`,
        type: 'system',
        timestamp: new Date().toLocaleTimeString('en-US', { hour: '2-digit', minute: '2-digit' }),
      };
      setMessages([...messages, newMessage]);
      setBidAmount('');
      
      // Reset timer if under 30 seconds
      if (timeLeft < 30) {
        setTimeLeft(30);
      }
    } else {
      alert('Bid must be higher than current bid');
    }
  };
  
  const handleBuyNow = () => {
    if (confirm(`Buy now for $${currentItem.buyNowPrice?.toLocaleString()}?`)) {
      const newMessage: ChatMessage = {
        id: Date.now().toString(),
        user: 'System',
        message: `Auction ended! Buy-now executed by You`,
        type: 'system',
        timestamp: new Date().toLocaleTimeString('en-US', { hour: '2-digit', minute: '2-digit' }),
      };
      setMessages([...messages, newMessage]);
      setTimeLeft(0);
    }
  };
  
  const handleSendMessage = (e: React.FormEvent) => {
    e.preventDefault();
    if (chatInput.trim()) {
      const newMessage: ChatMessage = {
        id: Date.now().toString(),
        user: 'You',
        message: chatInput,
        type: 'chat',
        timestamp: new Date().toLocaleTimeString('en-US', { hour: '2-digit', minute: '2-digit' }),
      };
      setMessages([...messages, newMessage]);
      setChatInput('');
    }
  };
  
  const isWarning = timeLeft > 0 && timeLeft <= 30;
  
  return (
    <div className="min-h-screen bg-gray-50">
      {/* Header */}
      <div className="bg-white border-b border-gray-300">
        <div className="max-w-7xl mx-auto px-6 py-4">
          <button
            onClick={onBack}
            className="text-sm text-gray-600 hover:text-black mb-2"
          >
            ← Exit Room
          </button>
          <h1>{roomName}</h1>
        </div>
      </div>
      
      {/* Main Content - Three Columns */}
      <div className="max-w-7xl mx-auto px-6 py-6">
        <div className="grid grid-cols-12 gap-6 h-[calc(100vh-200px)]">
          {/* Left Column - Upcoming Items */}
          <div className="col-span-3 border border-gray-300 bg-white overflow-y-auto">
            <div className="p-4 border-b border-gray-300 sticky top-0 bg-white">
              <h3>Upcoming Items</h3>
            </div>
            
            <div className="divide-y divide-gray-300">
              {upcomingItems.map((item) => (
                <div key={item.id} className="p-4 hover:bg-gray-50 transition-colors">
                  <div className="flex items-center gap-3 mb-2">
                    <span className="w-6 h-6 bg-gray-200 flex items-center justify-center text-xs">
                      {item.position}
                    </span>
                    <span className="text-sm flex-1">{item.name}</span>
                  </div>
                </div>
              ))}
            </div>
          </div>
          
          {/* Center Column - Auction Area */}
          <div className="col-span-6 border border-gray-300 bg-white flex flex-col">
            {/* Timer */}
            <div className={`p-4 border-b border-gray-300 flex items-center justify-between ${
              isWarning ? 'bg-black text-white' : 'bg-white'
            }`}>
              <div className="flex items-center gap-2">
                <Clock size={18} />
                <span className="text-sm">Time Remaining</span>
              </div>
              <span className="text-2xl tracking-tight">{formatTime(timeLeft)}</span>
            </div>
            
            {/* Item Display */}
            <div className="flex-1 overflow-y-auto">
              <div className="p-6">
                {/* Item Image */}
                <div className="aspect-[4/3] bg-gray-100 mb-6 overflow-hidden">
                  <img
                    src={currentItem.imageUrl}
                    alt={currentItem.name}
                    className="w-full h-full object-cover"
                  />
                </div>
                
                {/* Item Info */}
                <h2 className="mb-3">{currentItem.name}</h2>
                <p className="text-gray-600 mb-6">{currentItem.description}</p>
                
                {/* Current Bid */}
                <div className="mb-6 p-6 bg-gray-50 border border-gray-200">
                  <p className="text-sm text-gray-600 mb-2">Current Bid</p>
                  <div className="flex items-baseline gap-2 mb-2">
                    <DollarSign size={32} />
                    <span className="text-4xl">{currentItem.currentBid.toLocaleString()}</span>
                  </div>
                  <p className="text-sm text-gray-600">
                    Highest bidder: {currentItem.highestBidder === 'You' ? 'You' : currentItem.highestBidder}
                  </p>
                </div>
                
                {/* Bid Controls */}
                <div className="space-y-4">
                  <div className="flex gap-3">
                    <Input
                      type="number"
                      value={bidAmount}
                      onChange={(e) => setBidAmount(e.target.value)}
                      placeholder={`Min: $${(currentItem.currentBid + 1).toLocaleString()}`}
                      min={currentItem.currentBid + 1}
                      step="1"
                      className="flex-1"
                      disabled={timeLeft === 0}
                    />
                    <Button
                      onClick={handlePlaceBid}
                      disabled={!bidAmount || timeLeft === 0}
                      className="px-8"
                    >
                      Place Bid
                    </Button>
                  </div>
                  
                  {currentItem.buyNowPrice && (
                    <Button
                      variant="outline"
                      onClick={handleBuyNow}
                      disabled={timeLeft === 0}
                      className="w-full"
                    >
                      Buy Now - ${currentItem.buyNowPrice.toLocaleString()}
                    </Button>
                  )}
                </div>
              </div>
            </div>
          </div>
          
          {/* Right Column - Chat & Notifications */}
          <div className="col-span-3 border border-gray-300 bg-white flex flex-col">
            <div className="p-4 border-b border-gray-300 flex items-center gap-2">
              <MessageCircle size={18} />
              <h3>Activity</h3>
            </div>
            
            {/* Messages */}
            <div className="flex-1 overflow-y-auto p-4 space-y-3">
              {messages.map((msg) => (
                <div key={msg.id} className={`${
                  msg.type === 'system' ? 'bg-gray-100 p-3' : ''
                }`}>
                  <div className="flex items-baseline gap-2 mb-1">
                    <span className={`text-sm ${
                      msg.type === 'system' ? 'text-gray-700' : 'text-black'
                    }`}>
                      {msg.user}
                    </span>
                    <span className="text-xs text-gray-500">{msg.timestamp}</span>
                  </div>
                  <p className="text-sm text-gray-700">{msg.message}</p>
                </div>
              ))}
            </div>
            
            {/* Chat Input */}
            <form onSubmit={handleSendMessage} className="p-4 border-t border-gray-300">
              <div className="flex gap-2">
                <input
                  type="text"
                  value={chatInput}
                  onChange={(e) => setChatInput(e.target.value)}
                  placeholder="Type a message..."
                  className="flex-1 px-3 py-2 border border-gray-300 bg-white focus:outline-none focus:border-black transition-colors text-sm"
                />
                <button
                  type="submit"
                  disabled={!chatInput.trim()}
                  className="p-2 bg-black text-white hover:bg-gray-800 disabled:opacity-50 disabled:cursor-not-allowed transition-colors"
                >
                  <Send size={16} />
                </button>
              </div>
            </form>
          </div>
        </div>
      </div>
    </div>
  );
}
