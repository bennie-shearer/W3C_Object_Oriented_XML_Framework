#!/bin/bash
# Build script for XML Framework v3.0.6
# Author: Bennie Shearer (retired)

set -e

echo "Building XML Framework v3.0.6..."

# Create build directory
mkdir -p build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build . --parallel

echo ""
echo "Build complete!"
echo "Run tests with: ./build/test_xml_framework"
