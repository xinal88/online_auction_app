import React, { useState } from 'react';
import { Navigation } from './components/Navigation';
import { Login } from './components/screens/Login';
import { SignUp } from './components/screens/SignUp';
import { Home } from './components/screens/Home';
import { MyRooms } from './components/screens/MyRooms';
import { Account } from './components/screens/Account';
import { History } from './components/screens/History';
import { RoomSeller } from './components/screens/RoomSeller';
import { RoomBuyer } from './components/screens/RoomBuyer';

type Screen = 'login' | 'signup' | 'home' | 'rooms' | 'account' | 'history' | 'room-seller' | 'room-buyer';

interface User {
  id: string;
  username: string;
  email: string;
  bankName: string;
  bankAccount: string;
  balance: number;
}

export default function App() {
  const [currentScreen, setCurrentScreen] = useState<Screen>('login');
  const [user, setUser] = useState<User | null>(null);
  const [selectedRoomId, setSelectedRoomId] = useState<string | null>(null);
  
  const handleLogin = (email: string, password: string) => {
    // Mock login - in real app, this would authenticate with backend
    const mockUser: User = {
      id: '1',
      username: 'DemoUser',
      email: email,
      bankName: 'Chase Bank',
      bankAccount: '****1234',
      balance: 10000,
    };
    setUser(mockUser);
    setCurrentScreen('home');
  };
  
  const handleSignUp = (userData: any) => {
    // Mock signup - in real app, this would register with backend
    const newUser: User = {
      id: Date.now().toString(),
      username: userData.username,
      email: userData.email,
      bankName: userData.bankName,
      bankAccount: userData.bankAccount,
      balance: 0,
    };
    setUser(newUser);
    setCurrentScreen('home');
  };
  
  const handleLogout = () => {
    setUser(null);
    setCurrentScreen('login');
  };
  
  const handleJoinRoom = (roomId: string, isPrivate: boolean) => {
    if (isPrivate) {
      const password = prompt('This is a private room. Enter password:');
      if (!password) return;
      // In real app, verify password
    }
    setSelectedRoomId(roomId);
    setCurrentScreen('room-buyer');
  };
  
  const handleManageRoom = (roomId: string) => {
    setSelectedRoomId(roomId);
    setCurrentScreen('room-seller');
  };
  
  const handleNavigate = (screen: string) => {
    if (screen === 'home' || screen === 'rooms' || screen === 'account') {
      setCurrentScreen(screen as Screen);
    }
  };
  
  // Not logged in
  if (!user) {
    if (currentScreen === 'signup') {
      return (
        <SignUp
          onSignUp={handleSignUp}
          onNavigateToLogin={() => setCurrentScreen('login')}
        />
      );
    }
    return (
      <Login
        onLogin={handleLogin}
        onNavigateToSignUp={() => setCurrentScreen('signup')}
      />
    );
  }
  
  // Logged in - Show app
  return (
    <div className="min-h-screen bg-white">
      {/* Navigation - hide for room screens */}
      {currentScreen !== 'room-seller' && currentScreen !== 'room-buyer' && (
        <Navigation
          currentScreen={currentScreen}
          onNavigate={handleNavigate}
          user={user}
          onLogout={handleLogout}
        />
      )}
      
      {/* Screen Content */}
      {currentScreen === 'home' && (
        <Home onJoinRoom={handleJoinRoom} />
      )}
      
      {currentScreen === 'rooms' && (
        <MyRooms
          userId={user.id}
          onManageRoom={handleManageRoom}
          onJoinRoom={handleJoinRoom}
        />
      )}
      
      {currentScreen === 'account' && (
        <Account
          user={user}
          onNavigateToHistory={() => setCurrentScreen('history')}
          onUpdateUser={(userData) => setUser({ ...user, ...userData })}
        />
      )}
      
      {currentScreen === 'history' && (
        <History userId={user.id} onBack={() => setCurrentScreen('account')} />
      )}
      
      {currentScreen === 'room-seller' && selectedRoomId && (
        <RoomSeller
          roomId={selectedRoomId}
          onBack={() => setCurrentScreen('rooms')}
        />
      )}
      
      {currentScreen === 'room-buyer' && selectedRoomId && (
        <RoomBuyer
          roomId={selectedRoomId}
          onBack={() => setCurrentScreen('home')}
        />
      )}
    </div>
  );
}