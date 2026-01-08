import React, { useState } from 'react';
import { Input } from '../Input';
import { Button } from '../Button';

interface SignUpProps {
  onSignUp: (userData: any) => void;
  onNavigateToLogin: () => void;
}

export function SignUp({ onSignUp, onNavigateToLogin }: SignUpProps) {
  const [formData, setFormData] = useState({
    username: '',
    email: '',
    password: '',
    confirmPassword: '',
    bankAccount: '',
    bankName: '',
  });
  
  const handleChange = (field: string, value: string) => {
    setFormData(prev => ({ ...prev, [field]: value }));
  };
  
  const handleSubmit = (e: React.FormEvent) => {
    e.preventDefault();
    if (formData.password !== formData.confirmPassword) {
      alert('Passwords do not match');
      return;
    }
    onSignUp(formData);
  };
  
  return (
    <div className="min-h-screen bg-white flex items-center justify-center px-4 py-12">
      <div className="w-full max-w-md">
        <div className="text-center mb-8">
          <h1 className="text-2xl tracking-tight mb-2">Create Account</h1>
          <p className="text-gray-600">Register for a new account</p>
        </div>
        
        <div className="border border-gray-300 p-8 bg-white">
          <form onSubmit={handleSubmit} className="space-y-5">
            <Input
              label="Username"
              value={formData.username}
              onChange={(e) => handleChange('username', e.target.value)}
              placeholder="Choose a username"
              required
            />
            
            <Input
              label="Email"
              type="email"
              value={formData.email}
              onChange={(e) => handleChange('email', e.target.value)}
              placeholder="Enter your email"
              required
            />
            
            <Input
              label="Password"
              type="password"
              value={formData.password}
              onChange={(e) => handleChange('password', e.target.value)}
              placeholder="Create a password"
              required
            />
            
            <Input
              label="Confirm Password"
              type="password"
              value={formData.confirmPassword}
              onChange={(e) => handleChange('confirmPassword', e.target.value)}
              placeholder="Confirm your password"
              required
            />
            
            <div className="pt-4 border-t border-gray-200">
              <p className="text-sm text-gray-600 mb-4">Banking Information</p>
              
              <div className="space-y-5">
                <Input
                  label="Bank Account Number"
                  value={formData.bankAccount}
                  onChange={(e) => handleChange('bankAccount', e.target.value)}
                  placeholder="Enter account number"
                  required
                />
                
                <Input
                  label="Bank Name"
                  value={formData.bankName}
                  onChange={(e) => handleChange('bankName', e.target.value)}
                  placeholder="Enter bank name"
                  required
                />
              </div>
            </div>
            
            <Button type="submit" className="w-full mt-6">
              Sign Up
            </Button>
          </form>
          
          <div className="mt-6 text-center">
            <span className="text-gray-600">Already have an account? </span>
            <button
              onClick={onNavigateToLogin}
              className="text-black underline hover:no-underline"
            >
              Sign In
            </button>
          </div>
        </div>
      </div>
    </div>
  );
}
