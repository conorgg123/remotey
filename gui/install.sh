#!/bin/bash

# Installation script for LlamaTime Desktop
# This script installs the application to /usr/local/bin and sets up desktop integration

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BINARY_PATH="$SCRIPT_DIR/build/llama-desktop"
INSTALL_DIR="/usr/local/bin"
DESKTOP_DIR="$HOME/.local/share/applications"
ICON_DIR="$HOME/.local/share/icons/hicolor/48x48/apps"

echo "=== LlamaTime Desktop Installation ==="
echo ""

# Check if binary exists
if [ ! -f "$BINARY_PATH" ]; then
    echo "Error: Binary not found at $BINARY_PATH"
    echo "Please build the project first:"
    echo "  cd gui"
    echo "  mkdir -p build && cd build"
    echo "  cmake .."
    echo "  make -j$(nproc)"
    exit 1
fi

echo "Found binary: $BINARY_PATH"
echo ""

# Install binary
echo "Installing binary to $INSTALL_DIR..."
sudo cp "$BINARY_PATH" "$INSTALL_DIR/llama-desktop"
sudo chmod +x "$INSTALL_DIR/llama-desktop"
echo "  ✓ Binary installed"
echo ""

# Create directories for desktop entry and icon
echo "Setting up desktop integration..."
mkdir -p "$DESKTOP_DIR"
mkdir -p "$ICON_DIR"

# Update desktop entry with correct paths
echo "Updating desktop entry..."
cat > "$DESKTOP_DIR/llama-desktop.desktop" << 'EOF'
[Desktop Entry]
Name=LlamaTime Desktop
Comment=Local LLM Server Manager for Linux
Exec=/usr/local/bin/llama-desktop
Icon=llama-desktop
Terminal=false
Type=Application
Categories=Development;Utility;
Keywords=LLM;AI;Machine Learning;GPU;Server;
StartupNotify=true
EOF

echo "  ✓ Desktop entry created at $DESKTOP_DIR/llama-desktop.desktop"
echo ""

# Update desktop database
echo "Updating desktop database..."
update-desktop-database "$DESKTOP_DIR" 2>/dev/null || true
echo "  ✓ Desktop database updated"
echo ""

echo "=== Installation Complete ==="
echo ""
echo "You can now:"
echo "  1. Run from terminal: llama-desktop"
echo "  2. Find in application menu: Search for 'LlamaTime Desktop'"
echo ""
echo "To uninstall, run:"
echo "  sudo rm /usr/local/bin/llama-desktop"
echo "  rm $DESKTOP_DIR/llama-desktop.desktop"
echo "  update-desktop-database $DESKTOP_DIR"