import React, { useState } from 'react';
import { History as HistoryIcon, Clock, DollarSign, ArrowLeft } from 'lucide-react';

interface HistoryProps {
  userId: string;
  onBack?: () => void;
}

interface HistoryItem {
  id: string;
  type: 'bid' | 'join' | 'deposit' | 'redeem' | 'win' | 'lose';
  description: string;
  amount?: number;
  timestamp: string;
  status?: string;
}

const mockHistory: HistoryItem[] = [
  {
    id: '1',
    type: 'bid',
    description: 'Placed bid on Vintage Rolex Submariner',
    amount: 8500,
    timestamp: '2026-01-06 14:30',
    status: 'Active',
  },
  {
    id: '2',
    type: 'join',
    description: 'Joined Luxury Watches Auction',
    timestamp: '2026-01-06 14:15',
  },
  {
    id: '3',
    type: 'deposit',
    description: 'Deposited funds',
    amount: 5000,
    timestamp: '2026-01-06 13:00',
  },
  {
    id: '4',
    type: 'win',
    description: 'Won auction for Antique Desk Lamp',
    amount: 450,
    timestamp: '2026-01-05 18:45',
    status: 'Completed',
  },
  {
    id: '5',
    type: 'bid',
    description: 'Placed bid on Leica M6 Film Camera',
    amount: 1200,
    timestamp: '2026-01-05 16:20',
    status: 'Outbid',
  },
  {
    id: '6',
    type: 'join',
    description: 'Joined Vintage Photography',
    timestamp: '2026-01-05 16:10',
  },
  {
    id: '7',
    type: 'lose',
    description: 'Lost auction for Abstract Modern Art',
    amount: 3000,
    timestamp: '2026-01-04 20:00',
    status: 'Ended',
  },
  {
    id: '8',
    type: 'redeem',
    description: 'Redeemed funds',
    amount: 2000,
    timestamp: '2026-01-04 15:30',
  },
];

export function History({ userId, onBack }: HistoryProps) {
  const [filter, setFilter] = useState<string>('all');
  
  const filteredHistory = filter === 'all'
    ? mockHistory
    : mockHistory.filter(item => item.type === filter);
  
  const getTypeIcon = (type: string) => {
    switch (type) {
      case 'deposit':
      case 'redeem':
      case 'win':
      case 'lose':
        return <DollarSign size={16} />;
      default:
        return <Clock size={16} />;
    }
  };
  
  const getTypeColor = (type: string) => {
    switch (type) {
      case 'win':
        return 'bg-black text-white';
      case 'lose':
        return 'bg-gray-400 text-white';
      case 'deposit':
        return 'bg-gray-200 text-gray-700';
      case 'redeem':
        return 'bg-gray-200 text-gray-700';
      default:
        return 'bg-gray-100 text-gray-700';
    }
  };
  
  return (
    <div className="max-w-4xl mx-auto px-6 py-8">
      <div className="mb-8">
        <h1 className="mb-2">Activity History</h1>
        <p className="text-gray-600">View your auction and transaction history</p>
      </div>
      
      {/* Filters */}
      <div className="flex gap-2 mb-6 border-b border-gray-300 pb-4">
        <button
          onClick={() => setFilter('all')}
          className={`px-4 py-2 text-sm transition-colors ${
            filter === 'all'
              ? 'bg-black text-white'
              : 'bg-white text-black border border-gray-300 hover:bg-gray-100'
          }`}
        >
          All
        </button>
        <button
          onClick={() => setFilter('bid')}
          className={`px-4 py-2 text-sm transition-colors ${
            filter === 'bid'
              ? 'bg-black text-white'
              : 'bg-white text-black border border-gray-300 hover:bg-gray-100'
          }`}
        >
          Bids
        </button>
        <button
          onClick={() => setFilter('join')}
          className={`px-4 py-2 text-sm transition-colors ${
            filter === 'join'
              ? 'bg-black text-white'
              : 'bg-white text-black border border-gray-300 hover:bg-gray-100'
          }`}
        >
          Rooms
        </button>
        <button
          onClick={() => setFilter('deposit')}
          className={`px-4 py-2 text-sm transition-colors ${
            filter === 'deposit'
              ? 'bg-black text-white'
              : 'bg-white text-black border border-gray-300 hover:bg-gray-100'
          }`}
        >
          Deposits
        </button>
        <button
          onClick={() => setFilter('redeem')}
          className={`px-4 py-2 text-sm transition-colors ${
            filter === 'redeem'
              ? 'bg-black text-white'
              : 'bg-white text-black border border-gray-300 hover:bg-gray-100'
          }`}
        >
          Redeems
        </button>
      </div>
      
      {/* History Timeline */}
      <div className="space-y-4">
        {filteredHistory.map(item => (
          <div
            key={item.id}
            className="border border-gray-300 bg-white p-5 hover:border-black transition-colors"
          >
            <div className="flex items-start justify-between">
              <div className="flex-1">
                <div className="flex items-center gap-2 mb-2">
                  <span className={`px-2 py-1 text-xs ${getTypeColor(item.type)} flex items-center gap-1`}>
                    {getTypeIcon(item.type)}
                    {item.type.charAt(0).toUpperCase() + item.type.slice(1)}
                  </span>
                  {item.status && (
                    <span className="text-xs text-gray-500">• {item.status}</span>
                  )}
                </div>
                
                <p className="mb-1">{item.description}</p>
                <p className="text-sm text-gray-600">{item.timestamp}</p>
              </div>
              
              {item.amount !== undefined && (
                <div className="text-right">
                  <p className={`text-lg ${
                    item.type === 'deposit' || item.type === 'win'
                      ? 'text-black'
                      : 'text-gray-600'
                  }`}>
                    {item.type === 'deposit' || item.type === 'win' ? '+' : '-'}
                    ${item.amount.toLocaleString()}
                  </p>
                </div>
              )}
            </div>
          </div>
        ))}
      </div>
      
      {filteredHistory.length === 0 && (
        <div className="text-center py-16 text-gray-500">
          No activity found
        </div>
      )}
    </div>
  );
}