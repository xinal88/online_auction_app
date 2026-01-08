import React from 'react';

interface InputProps extends React.InputHTMLAttributes<HTMLInputElement> {
  label?: string;
  error?: string;
}

export function Input({ label, error, className = '', ...props }: InputProps) {
  return (
    <div className="flex flex-col gap-1.5">
      {label && (
        <label className="text-sm text-gray-700">
          {label}
        </label>
      )}
      <input
        className={`px-4 py-2 border border-gray-300 bg-white focus:outline-none focus:border-black transition-colors ${className}`}
        {...props}
      />
      {error && (
        <span className="text-sm text-gray-600">{error}</span>
      )}
    </div>
  );
}
