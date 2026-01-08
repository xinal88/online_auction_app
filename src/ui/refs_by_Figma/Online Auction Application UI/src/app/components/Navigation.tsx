import React, { useState } from 'react';
import { User, LogOut } from 'lucide-react';

interface NavigationProps {
  currentScreen: string;
  onNavigate: (screen: string) => void;
  user: any;
  onLogout: () => void;
}

export function Navigation({ currentScreen, onNavigate, user, onLogout }: NavigationProps) {
  const [showDropdown, setShowDropdown] = useState(false);
  
  const navItems = [
    { id: 'home', label: 'Home' },
    { id: 'rooms', label: 'Rooms' },
    { id: 'account', label: 'Account' },
  ];
  
  return (
    <nav className="border-b border-gray-300 bg-white">
      <div className="max-w-7xl mx-auto px-6">
        <div className="flex items-center justify-between h-16">
          {/* Logo */}
          <div className="text-xl tracking-tight">
            Auction Application
          </div>
          
          {/* Navigation tabs */}
          <div className="flex items-center gap-8">
            {navItems.map((item) => (
              <button
                key={item.id}
                onClick={() => onNavigate(item.id)}
                className={`relative py-1 transition-colors ${
                  currentScreen === item.id
                    ? 'text-black'
                    : 'text-gray-500 hover:text-black'
                }`}
              >
                {item.label}
                {currentScreen === item.id && (
                  <div className="absolute bottom-0 left-0 right-0 h-0.5 bg-black" />
                )}
              </button>
            ))}
          </div>
          
          {/* User menu */}
          <div className="relative">
            <button
              onClick={() => setShowDropdown(!showDropdown)}
              className="flex items-center gap-2 p-2 hover:bg-gray-100 transition-colors"
            >
              <div className="w-8 h-8 bg-black text-white flex items-center justify-center">
                <User size={16} />
              </div>
              <span className="text-sm">{user?.username || 'User'}</span>
            </button>
            
            {showDropdown && (
              <>
                <div 
                  className="fixed inset-0 z-10"
                  onClick={() => setShowDropdown(false)}
                />
                <div className="absolute right-0 mt-2 w-48 bg-white border border-gray-300 shadow-lg z-20">
                  <button
                    onClick={() => {
                      onNavigate('account');
                      setShowDropdown(false);
                    }}
                    className="w-full px-4 py-2.5 text-left hover:bg-gray-100 transition-colors flex items-center gap-2"
                  >
                    <User size={16} />
                    Profile
                  </button>
                  <button
                    onClick={() => {
                      onLogout();
                      setShowDropdown(false);
                    }}
                    className="w-full px-4 py-2.5 text-left hover:bg-gray-100 transition-colors flex items-center gap-2 border-t border-gray-200"
                  >
                    <LogOut size={16} />
                    Logout
                  </button>
                </div>
              </>
            )}
          </div>
        </div>
      </div>
    </nav>
  );
}
