#!/bin/bash

# Script to push auction_app_official to GitHub
# Repository: https://github.com/xinal88/online_auction_app

echo "=== Pushing auction_app_official to GitHub ==="

# Initialize git if not already initialized
if [ ! -d ".git" ]; then
    echo "Initializing git repository..."
    git init
    echo "Git repository initialized."
fi

# Add remote if not exists
if ! git remote | grep -q "origin"; then
    echo "Adding remote origin..."
    git remote add origin https://github.com/xinal88/online_auction_app.git
else
    echo "Remote origin already exists."
    git remote set-url origin https://github.com/xinal88/online_auction_app.git
fi

# Create .gitignore if not exists
if [ ! -f ".gitignore" ]; then
    echo "Creating .gitignore..."
    cat > .gitignore << 'EOF'
# Build artifacts
build/
*.o
*.exe
server
client
*.out

# Qt build files
*.pro.user
*.pro.user.*
.qmake.stash
Makefile
moc_*.cpp
ui_*.h
qrc_*.cpp

# IDE files
.vscode/
.idea/
*.swp
*.swo
*~

# OS files
.DS_Store
Thumbs.db

# Database
*.db
*.sqlite

# Logs
*.log
EOF
fi

# Stage all files
echo "Staging files..."
git add .

# Commit
echo "Committing changes..."
git commit -m "Initial commit: Online Auction Application

Features:
- Client-Server architecture with Qt GUI
- PostgreSQL database integration
- Real-time bidding system
- User authentication and account management
- Auction room management
- Notification system
- Chat functionality"

# Push to GitHub
echo "Pushing to GitHub..."
git branch -M main
git push -u origin main --force

echo ""
echo "=== Push completed! ==="
echo "Repository: https://github.com/xinal88/online_auction_app"
