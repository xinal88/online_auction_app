#!/bin/bash
# Setup and compile auction server

set -e

echo "=== Auction Server Setup ==="

# Get Windows IP
WINDOWS_IP=$(ip route show | grep -i default | awk '{ print $3}')

if [ -z "$WINDOWS_IP" ]; then
    echo "Error: Could not detect Windows IP"
    exit 1
fi

echo "Windows IP detected: $WINDOWS_IP"

# Update connection string in server.c
echo "Updating database connection string..."
sed -i "s|postgresql://trung:123@localhost/auction|postgresql://trung:123@$WINDOWS_IP/auction|g" src/server/server.c

echo "Connection string updated to: postgresql://trung:123@$WINDOWS_IP/auction"

# Install dependencies if needed
echo "Checking dependencies..."
if ! dpkg -l | grep -q libpq-dev; then
    echo "Installing PostgreSQL client library..."
    sudo apt update
    sudo apt install -y libpq-dev gcc make
fi

# Compile server
echo "Compiling server..."
make clean
make

if [ -f "./server" ]; then
    echo ""
    echo "=== Setup Complete! ==="
    echo "Server compiled successfully."
    echo "Database: postgresql://trung:123@$WINDOWS_IP/auction"
    echo ""
    echo "To start the server, run:"
    echo "  ./server"
    echo ""
else
    echo "Error: Server compilation failed"
    exit 1
fi
