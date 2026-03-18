#!/bin/bash

# LlamaTime Desktop - Build and Run Script

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$SCRIPT_DIR/build"

echo "=========================================="
echo "  LlamaTime Desktop - Build & Run Script"
echo "=========================================="
echo ""

# Check if build directory exists
if [ ! -d "$BUILD_DIR" ]; then
    echo "Creating build directory..."
    mkdir -p "$BUILD_DIR"
fi

# Check if we should build
if [ ! -f "$BUILD_DIR/llama-desktop-server" ]; then
    echo "Building application..."
    cd "$BUILD_DIR"
    cmake ..
    make -j$(nproc)
    echo ""
    echo "Build complete!"
else
    echo "Build already exists, skipping build step."
fi

echo ""
echo "Starting LlamaTime Desktop..."
echo ""

# Run the application
"$BUILD_DIR/llama-desktop-server"