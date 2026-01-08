import React, { useState } from 'react';
import { Input } from '../Input';
import { Button } from '../Button';

interface LoginProps {
  onLogin: (email: string, password: string) => void;
  onNavigateToSignUp: () => void;
}

export function Login({ onLogin, onNavigateToSignUp }: LoginProps) {
  const [email, setEmail] = useState('');
  const [password, setPassword] = useState('');
  
  const handleSubmit = (e: React.FormEvent) => {
    e.preventDefault();
    onLogin(email, password);
  };
  
  return (
    <div className="min-h-screen bg-white flex items-center justify-center px-4">
      <div className="w-full max-w-md">
        <div className="text-center mb-8">
          <h1 className="text-2xl tracking-tight mb-2">Auction Application</h1>
          <p className="text-gray-600">Sign in to your account</p>
        </div>
        
        <div className="border border-gray-300 p-8 bg-white">
          <form onSubmit={handleSubmit} className="space-y-6">
            <Input
              label="Email"
              type="email"
              value={email}
              onChange={(e) => setEmail(e.target.value)}
              placeholder="Enter your email"
              required
            />
            
            <Input
              label="Password"
              type="password"
              value={password}
              onChange={(e) => setPassword(e.target.value)}
              placeholder="Enter your password"
              required
            />
            
            <Button type="submit" className="w-full">
              Sign In
            </Button>
          </form>
          
          <div className="mt-6 text-center">
            <span className="text-gray-600">Don't have an account? </span>
            <button
              onClick={onNavigateToSignUp}
              className="text-black underline hover:no-underline"
            >
              Sign Up
            </button>
          </div>
        </div>
      </div>
    </div>
  );
}
