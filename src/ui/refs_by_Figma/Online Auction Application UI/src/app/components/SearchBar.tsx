import React, { useState } from 'react';
import { Search, ChevronDown, X } from 'lucide-react';

interface SearchBarProps {
  onSearch: (query: string, mode: 'items' | 'rooms', filters?: any) => void;
}

export function SearchBar({ onSearch }: SearchBarProps) {
  const [query, setQuery] = useState('');
  const [mode, setMode] = useState<'items' | 'rooms'>('items');
  const [showAdvanced, setShowAdvanced] = useState(false);
  const [filters, setFilters] = useState({
    auctionTime: [] as string[],
    roomStatus: [] as string[],
  });
  
  const handleSearch = () => {
    onSearch(query, mode, filters);
  };
  
  const toggleFilter = (category: 'auctionTime' | 'roomStatus', value: string) => {
    setFilters(prev => ({
      ...prev,
      [category]: prev[category].includes(value)
        ? prev[category].filter(v => v !== value)
        : [...prev[category], value],
    }));
  };
  
  const clearFilters = () => {
    setFilters({
      auctionTime: [],
      roomStatus: [],
    });
  };
  
  const hasActiveFilters = filters.auctionTime.length > 0 || filters.roomStatus.length > 0;
  
  return (
    <div className="w-full">
      {/* Search mode tabs */}
      <div className="flex border-b border-gray-300 mb-6">
        <button
          onClick={() => setMode('items')}
          className={`px-6 py-3 relative ${
            mode === 'items' ? 'text-black' : 'text-gray-500'
          }`}
        >
          Search by Items
          {mode === 'items' && (
            <div className="absolute bottom-0 left-0 right-0 h-0.5 bg-black" />
          )}
        </button>
        <button
          onClick={() => setMode('rooms')}
          className={`px-6 py-3 relative ${
            mode === 'rooms' ? 'text-black' : 'text-gray-500'
          }`}
        >
          Search by Rooms
          {mode === 'rooms' && (
            <div className="absolute bottom-0 left-0 right-0 h-0.5 bg-black" />
          )}
        </button>
      </div>
      
      {/* Main search bar */}
      <div className="flex gap-3 mb-4">
        <div className="flex-1 relative">
          <Search className="absolute left-4 top-1/2 -translate-y-1/2 text-gray-400" size={20} />
          <input
            type="text"
            value={query}
            onChange={(e) => setQuery(e.target.value)}
            onKeyDown={(e) => e.key === 'Enter' && handleSearch()}
            placeholder={`Search for auction ${mode}...`}
            className="w-full pl-12 pr-4 py-3 border border-gray-300 bg-white focus:outline-none focus:border-black transition-colors"
          />
        </div>
        
        <button
          onClick={() => setShowAdvanced(!showAdvanced)}
          className={`px-6 py-3 border transition-colors flex items-center gap-2 ${
            showAdvanced || hasActiveFilters
              ? 'border-black bg-black text-white'
              : 'border-gray-300 text-black hover:bg-gray-100'
          }`}
        >
          Advanced
          <ChevronDown 
            size={16} 
            className={`transition-transform ${showAdvanced ? 'rotate-180' : ''}`}
          />
        </button>
        
        <button
          onClick={handleSearch}
          className="px-8 py-3 bg-black text-white hover:bg-gray-800 transition-colors"
        >
          Search
        </button>
      </div>
      
      {/* Advanced search panel */}
      {showAdvanced && (
        <div className="border border-gray-300 p-6 bg-gray-50 mb-6">
          <div className="flex items-center justify-between mb-4">
            <h3 className="text-sm">Advanced Filters</h3>
            {hasActiveFilters && (
              <button
                onClick={clearFilters}
                className="text-sm text-gray-600 hover:text-black flex items-center gap-1"
              >
                <X size={14} />
                Clear All
              </button>
            )}
          </div>
          
          <div className="grid grid-cols-2 gap-8">
            {/* Auction Time */}
            <div>
              <label className="block text-sm text-gray-700 mb-3">Auction Time</label>
              <div className="space-y-2">
                {['Upcoming', 'Live', 'Ended'].map((option) => (
                  <label key={option} className="flex items-center gap-2 cursor-pointer">
                    <input
                      type="checkbox"
                      checked={filters.auctionTime.includes(option.toLowerCase())}
                      onChange={() => toggleFilter('auctionTime', option.toLowerCase())}
                      className="w-4 h-4 accent-black"
                    />
                    <span className="text-sm">{option}</span>
                  </label>
                ))}
              </div>
            </div>
            
            {/* Room Status */}
            <div>
              <label className="block text-sm text-gray-700 mb-3">Room Status</label>
              <div className="space-y-2">
                {['Public', 'Private'].map((option) => (
                  <label key={option} className="flex items-center gap-2 cursor-pointer">
                    <input
                      type="checkbox"
                      checked={filters.roomStatus.includes(option.toLowerCase())}
                      onChange={() => toggleFilter('roomStatus', option.toLowerCase())}
                      className="w-4 h-4 accent-black"
                    />
                    <span className="text-sm">{option}</span>
                  </label>
                ))}
              </div>
            </div>
          </div>
        </div>
      )}
    </div>
  );
}
