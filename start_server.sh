#!/bin/bash
# Quick start script for auction server

echo "=== Starting Auction Server ==="
echo ""

# Get Windows IP from WSL
WINDOWS_IP=$(cat /etc/resolv.conf | grep nameserver | awk '{print $2}')
echo "Detected Windows IP: $WINDOWS_IP"

# Set database connection string
# Priority: 1. Environment variable, 2. Windows IP, 3. localhost
if [ -z "$DB_CONN_STRING" ]; then
    # Try Windows IP first
    export DB_CONN_STRING="postgresql://trung:123@${WINDOWS_IP}/auction"
    echo "Using database connection: $DB_CONN_STRING"

    # Test connection
    echo "Testing database connection..."
    if psql "$DB_CONN_STRING" -c "SELECT 1;" > /dev/null 2>&1; then
        echo "✓ Database connection successful!"
    else
        echo "✗ Cannot connect to database at $WINDOWS_IP"
        echo "  Trying localhost..."
        export DB_CONN_STRING="postgresql://trung:123@localhost/auction"
        if psql "$DB_CONN_STRING" -c "SELECT 1;" > /dev/null 2>&1; then
            echo "✓ Database connection successful (localhost)!"
        else
            echo "✗ Cannot connect to database"
            echo ""
            echo "Please ensure:"
            echo "  1. PostgreSQL is running"
            echo "  2. Database 'auction' exists"
            echo "  3. User 'trung' with password '123' has access"
            echo "  4. pg_hba.conf allows connections from WSL"
            echo ""
            echo "Or set DB_CONN_STRING environment variable manually:"
            echo "  export DB_CONN_STRING='postgresql://user:pass@host/database'"
            exit 1
        fi
    fi
else
    echo "Using custom database connection: $DB_CONN_STRING"
fi

echo ""
echo "Server will listen on port 5500"
echo "Press Ctrl+C to stop"
echo "========================================"
echo ""

# Run server
./server
