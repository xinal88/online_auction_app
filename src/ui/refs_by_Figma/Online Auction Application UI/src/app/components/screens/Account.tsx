import React, { useState } from 'react';
import { DollarSign, Settings } from 'lucide-react';
import { Button } from '../Button';
import { Input } from '../Input';

interface AccountProps {
  user: any;
  onNavigateToHistory: () => void;
  onUpdateUser: (userData: any) => void;
}

export function Account({ user, onNavigateToHistory, onUpdateUser }: AccountProps) {
  const [balance, setBalance] = useState(user?.balance || 10000);
  const [showDepositModal, setShowDepositModal] = useState(false);
  const [showRedeemModal, setShowRedeemModal] = useState(false);
  const [amount, setAmount] = useState('');
  
  const handleDeposit = (e: React.FormEvent) => {
    e.preventDefault();
    const depositAmount = parseFloat(amount);
    if (depositAmount > 0) {
      setBalance(balance + depositAmount);
      setShowDepositModal(false);
      setAmount('');
    }
  };
  
  const handleRedeem = (e: React.FormEvent) => {
    e.preventDefault();
    const redeemAmount = parseFloat(amount);
    if (redeemAmount > 0 && redeemAmount <= balance) {
      setBalance(balance - redeemAmount);
      setShowRedeemModal(false);
      setAmount('');
    } else {
      alert('Insufficient balance');
    }
  };
  
  return (
    <div className="max-w-4xl mx-auto px-6 py-8">
      <div className="mb-8">
        <h1 className="mb-2">Account</h1>
        <p className="text-gray-600">Manage your profile and finances</p>
      </div>
      
      {/* Account Balance Card */}
      <div className="border border-gray-300 bg-white p-8 mb-6">
        <div className="flex items-center justify-between mb-8">
          <div>
            <p className="text-sm text-gray-600 mb-2">Account Balance</p>
            <div className="flex items-baseline gap-2">
              <DollarSign size={32} className="text-black" />
              <span className="text-4xl">{balance.toLocaleString()}</span>
            </div>
          </div>
          
          <div className="flex gap-3">
            <Button
              variant="outline"
              onClick={() => setShowDepositModal(true)}
            >
              Deposit
            </Button>
            <Button
              variant="outline"
              onClick={() => setShowRedeemModal(true)}
            >
              Redeem
            </Button>
          </div>
        </div>
      </div>
      
      {/* User Information */}
      <div className="border border-gray-300 bg-white p-8 mb-6">
        <div className="flex items-center justify-between mb-6">
          <h3>Profile Information</h3>
          <button className="text-sm text-gray-600 hover:text-black flex items-center gap-1">
            <Settings size={16} />
            Edit
          </button>
        </div>
        
        <div className="grid grid-cols-2 gap-6">
          <div>
            <p className="text-sm text-gray-600 mb-1">Username</p>
            <p>{user?.username || 'User'}</p>
          </div>
          
          <div>
            <p className="text-sm text-gray-600 mb-1">Email</p>
            <p>{user?.email || 'user@example.com'}</p>
          </div>
        </div>
      </div>
      
      {/* Banking Information */}
      <div className="border border-gray-300 bg-white p-8 mb-6">
        <div className="flex items-center justify-between mb-6">
          <h3>Banking Information</h3>
          <button className="text-sm text-gray-600 hover:text-black flex items-center gap-1">
            <Settings size={16} />
            Edit
          </button>
        </div>
        
        <div className="grid grid-cols-2 gap-6">
          <div>
            <p className="text-sm text-gray-600 mb-1">Bank Name</p>
            <p>{user?.bankName || 'Chase Bank'}</p>
          </div>
          
          <div>
            <p className="text-sm text-gray-600 mb-1">Account Number</p>
            <p>{user?.bankAccount || '****1234'}</p>
          </div>
        </div>
      </div>
      
      {/* Actions */}
      <div className="flex gap-3">
        <Button
          variant="outline"
          onClick={onNavigateToHistory}
          className="flex-1"
        >
          View History
        </Button>
      </div>
      
      {/* Deposit Modal */}
      {showDepositModal && (
        <div className="fixed inset-0 bg-black bg-opacity-50 flex items-center justify-center z-50 p-4">
          <div className="bg-white border border-gray-300 max-w-md w-full p-6">
            <h2 className="mb-6">Deposit Funds</h2>
            
            <form onSubmit={handleDeposit} className="space-y-5">
              <Input
                label="Amount"
                type="number"
                value={amount}
                onChange={(e) => setAmount(e.target.value)}
                placeholder="Enter amount"
                min="0"
                step="0.01"
                required
              />
              
              <div className="flex gap-3 pt-4">
                <Button
                  type="button"
                  variant="outline"
                  className="flex-1"
                  onClick={() => {
                    setShowDepositModal(false);
                    setAmount('');
                  }}
                >
                  Cancel
                </Button>
                <Button type="submit" className="flex-1">
                  Deposit
                </Button>
              </div>
            </form>
          </div>
        </div>
      )}
      
      {/* Redeem Modal */}
      {showRedeemModal && (
        <div className="fixed inset-0 bg-black bg-opacity-50 flex items-center justify-center z-50 p-4">
          <div className="bg-white border border-gray-300 max-w-md w-full p-6">
            <h2 className="mb-6">Redeem Funds</h2>
            
            <div className="mb-4 p-4 bg-gray-50 border border-gray-200">
              <p className="text-sm text-gray-600 mb-1">Available Balance</p>
              <p className="text-xl">${balance.toLocaleString()}</p>
            </div>
            
            <form onSubmit={handleRedeem} className="space-y-5">
              <Input
                label="Amount"
                type="number"
                value={amount}
                onChange={(e) => setAmount(e.target.value)}
                placeholder="Enter amount"
                min="0"
                step="0.01"
                max={balance}
                required
              />
              
              <div className="flex gap-3 pt-4">
                <Button
                  type="button"
                  variant="outline"
                  className="flex-1"
                  onClick={() => {
                    setShowRedeemModal(false);
                    setAmount('');
                  }}
                >
                  Cancel
                </Button>
                <Button type="submit" className="flex-1">
                  Redeem
                </Button>
              </div>
            </form>
          </div>
        </div>
      )}
    </div>
  );
}
