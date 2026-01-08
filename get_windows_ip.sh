#!/bin/bash
# Script to get Windows host IP from WSL

# Get Windows host IP
WINDOWS_IP=$(ip route show | grep -i default | awk '{ print $3}')

if [ -z "$WINDOWS_IP" ]; then
    echo "Error: Could not detect Windows IP"
    exit 1
fi

echo "Windows IP detected: $WINDOWS_IP"
echo "$WINDOWS_IP"
