#!/bin/bash

# LlamaTime Desktop - Development Run Script
# This script allows you to run the application during development
# without a full rebuild every time

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$SCRIPT_DIR/build"
EXECUTABLE="$BUILD_DIR/llama-desktop"

echo "=========================================="
echo "  LlamaTime Desktop - Development Run"
echo "=========================================="
echo ""

# Check if executable exists
if [ ! -f "$EXECUTABLE" ]; then
    echo "Executable not found. Building application..."
    echo ""
    cd "$BUILD_DIR"
    cmake .. > /dev/null 2>&1
    make -j$(nproc) 2>&1 | tail -20
    echo ""
    echo "Build complete!"
    echo ""
fi

# Check if executable exists after build
if [ ! -f "$EXECUTABLE" ]; then
    echo "ERROR: Build failed or executable not found at $EXECUTABLE"
    exit 1
fi

echo "Starting LlamaTime Desktop..."
echo ""
echo "Note: This application requires a display (X11/Wayland) to run."
echo "If you're in a headless environment, you may need to use Xvfb:"
echo "  Xvfb :99 -screen 0 1024x768x24 &"
echo "  DISPLAY=:99 ./gui/run-dev.sh"
echo ""

# Run the application
exec "$EXECUTABLE"