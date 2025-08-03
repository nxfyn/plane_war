#!/bin/bash

echo "Installing dependencies for Plane War game..."
echo "This script requires sudo privileges."
echo ""

# Update package list
echo "Updating package list..."
sudo apt-get update

# Install SFML
echo "Installing SFML development libraries..."
sudo apt-get install -y libsfml-dev

# Install build tools if not present
echo "Installing build tools..."
sudo apt-get install -y g++ make cmake

echo ""
echo "Installation complete!"
echo "You can now build the game with: make"