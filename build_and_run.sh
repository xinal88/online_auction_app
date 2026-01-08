#!/bin/bash

# Build and Run Script for Auction Application
# This script automates the build and run process

set -e  # Exit on error

echo "========================================="
echo "  Auction Application - Build & Run"
echo "========================================="
echo ""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Function to print colored messages
print_success() {
    echo -e "${GREEN}✓ $1${NC}"
}

print_error() {
    echo -e "${RED}✗ $1${NC}"
}

print_info() {
    echo -e "${YELLOW}ℹ $1${NC}"
}

# Check if PostgreSQL is running
check_postgres() {
    print_info "Checking PostgreSQL..."
    if ! pg_isready -q; then
        print_error "PostgreSQL is not running!"
        echo "Please start PostgreSQL first:"
        echo "  sudo service postgresql start  # Linux"
        echo "  brew services start postgresql # macOS"
        exit 1
    fi
    print_success "PostgreSQL is running"
}

# Setup database
setup_database() {
    print_info "Setting up database..."
    
    # Check if database exists
    if psql -U trung -lqt | cut -d \| -f 1 | grep -qw auction; then
        print_info "Database 'auction' already exists"
        read -p "Do you want to reset the database? (y/N): " -n 1 -r
        echo
        if [[ $REPLY =~ ^[Yy]$ ]]; then
            print_info "Resetting database..."
            psql -U trung -d auction -f data/schema.sql > /dev/null 2>&1
            psql -U trung -d auction -f data/data.sql > /dev/null 2>&1
            print_success "Database reset complete"
        fi
    else
        print_info "Creating database 'auction'..."
        createdb -U trung auction
        psql -U trung -d auction -f data/schema.sql > /dev/null 2>&1
        psql -U trung -d auction -f data/data.sql > /dev/null 2>&1
        print_success "Database created and initialized"
    fi
}

# Build server
build_server() {
    print_info "Building server..."
    make clean > /dev/null 2>&1 || true
    if make server; then
        print_success "Server built successfully"
    else
        print_error "Server build failed"
        exit 1
    fi
}

# Build CLI client
build_client() {
    print_info "Building CLI client..."
    if make client; then
        print_success "CLI client built successfully"
    else
        print_error "CLI client build failed"
        exit 1
    fi
}

# Build GUI client
build_gui() {
    print_info "Building GUI client..."
    cd src/ui
    
    # Clean previous build
    rm -rf build 2>/dev/null || true
    mkdir -p build
    cd build
    
    # Run qmake and make
    if qmake ../auction_ui.pro && make -j4; then
        print_success "GUI client built successfully"
        cd ../../..
    else
        print_error "GUI client build failed"
        cd ../../..
        exit 1
    fi
}

# Run server in background
run_server() {
    print_info "Starting server..."
    
    # Kill existing server if running
    pkill -f "./server" 2>/dev/null || true
    sleep 1
    
    # Start server in background
    ./server > server.log 2>&1 &
    SERVER_PID=$!
    
    # Wait a bit for server to start
    sleep 2
    
    # Check if server is running
    if ps -p $SERVER_PID > /dev/null; then
        print_success "Server started (PID: $SERVER_PID)"
        echo $SERVER_PID > .server.pid
    else
        print_error "Server failed to start"
        cat server.log
        exit 1
    fi
}

# Run GUI client
run_gui() {
    print_info "Starting GUI client..."
    cd src/ui/build
    
    if [ -f "auction_ui" ]; then
        ./auction_ui &
        print_success "GUI client started"
    elif [ -f "auction_ui.exe" ]; then
        ./auction_ui.exe &
        print_success "GUI client started"
    else
        print_error "GUI executable not found"
        cd ../../..
        exit 1
    fi
    
    cd ../../..
}

# Stop server
stop_server() {
    if [ -f ".server.pid" ]; then
        SERVER_PID=$(cat .server.pid)
        if ps -p $SERVER_PID > /dev/null; then
            print_info "Stopping server (PID: $SERVER_PID)..."
            kill $SERVER_PID
            rm .server.pid
            print_success "Server stopped"
        fi
    fi
}

# Main menu
show_menu() {
    echo ""
    echo "What would you like to do?"
    echo "1) Full setup (database + build + run)"
    echo "2) Setup database only"
    echo "3) Build all (server + client + GUI)"
    echo "4) Build and run server"
    echo "5) Build and run GUI client"
    echo "6) Run server (already built)"
    echo "7) Run GUI client (already built)"
    echo "8) Stop server"
    echo "9) Clean build files"
    echo "0) Exit"
    echo ""
    read -p "Enter choice [0-9]: " choice
    
    case $choice in
        1)
            check_postgres
            setup_database
            build_server
            build_client
            build_gui
            run_server
            run_gui
            print_success "All done! Application is running."
            ;;
        2)
            check_postgres
            setup_database
            ;;
        3)
            build_server
            build_client
            build_gui
            ;;
        4)
            check_postgres
            build_server
            run_server
            ;;
        5)
            build_gui
            run_gui
            ;;
        6)
            check_postgres
            run_server
            ;;
        7)
            run_gui
            ;;
        8)
            stop_server
            ;;
        9)
            print_info "Cleaning build files..."
            make clean > /dev/null 2>&1 || true
            rm -rf src/ui/build 2>/dev/null || true
            rm -f server.log .server.pid
            print_success "Clean complete"
            ;;
        0)
            print_info "Goodbye!"
            exit 0
            ;;
        *)
            print_error "Invalid choice"
            ;;
    esac
}

# Trap Ctrl+C to cleanup
trap 'echo ""; print_info "Cleaning up..."; stop_server; exit 0' INT TERM

# Main execution
if [ $# -eq 0 ]; then
    # Interactive mode
    show_menu
else
    # Command line mode
    case $1 in
        setup)
            check_postgres
            setup_database
            ;;
        build)
            build_server
            build_client
            build_gui
            ;;
        run)
            check_postgres
            run_server
            run_gui
            ;;
        stop)
            stop_server
            ;;
        clean)
            make clean > /dev/null 2>&1 || true
            rm -rf src/ui/build 2>/dev/null || true
            rm -f server.log .server.pid
            print_success "Clean complete"
            ;;
        *)
            echo "Usage: $0 [setup|build|run|stop|clean]"
            echo "  Or run without arguments for interactive menu"
            exit 1
            ;;
    esac
fi

echo ""
print_info "Tip: Run '$0' without arguments for interactive menu"
