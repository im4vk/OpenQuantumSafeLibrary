#!/bin/bash

# liboqs Demo Build Script
# Builds the complete demonstration project

set -e  # Exit on any error

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/build"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# Print header
echo "════════════════════════════════════════════════════════════════"
echo "                    liboqs Demo Build Script                    "
echo "════════════════════════════════════════════════════════════════"
echo

# Check if liboqs is installed
print_status "Checking for liboqs installation..."

if pkg-config --exists liboqs; then
    LIBOQS_VERSION=$(pkg-config --modversion liboqs)
    print_success "Found liboqs version: $LIBOQS_VERSION"
else
    print_warning "liboqs not found via pkg-config, checking system paths..."
    
    # Check common installation paths
    LIBOQS_FOUND=0
    for path in "/usr/local/include/oqs" "/usr/include/oqs" "/opt/homebrew/include/oqs"; do
        if [ -d "$path" ]; then
            print_success "Found liboqs headers in: $path"
            LIBOQS_FOUND=1
            break
        fi
    done
    
    if [ $LIBOQS_FOUND -eq 0 ]; then
        print_error "liboqs not found! Please install it first:"
        echo
        echo "Option 1 - Package manager:"
        echo "  Ubuntu/Debian: sudo apt-get install liboqs-dev"
        echo "  macOS:         brew install liboqs"
        echo
        echo "Option 2 - Build from source:"
        echo "  git clone https://github.com/open-quantum-safe/liboqs.git"
        echo "  cd liboqs"
        echo "  mkdir build && cd build"
        echo "  cmake -GNinja -DCMAKE_INSTALL_PREFIX=/usr/local .."
        echo "  ninja && sudo ninja install"
        echo
        exit 1
    fi
fi

# Check for required tools
print_status "Checking build dependencies..."

command -v cmake >/dev/null 2>&1 || {
    print_error "cmake not found! Please install cmake."
    exit 1
}

if command -v ninja >/dev/null 2>&1; then
    GENERATOR="Ninja"
    BUILD_TOOL="ninja"
    print_success "Using Ninja build system"
elif command -v make >/dev/null 2>&1; then
    GENERATOR="Unix Makefiles"
    BUILD_TOOL="make"
    print_success "Using Make build system"
else
    print_error "Neither ninja nor make found! Please install one of them."
    exit 1
fi

# Create and enter build directory
print_status "Setting up build directory..."
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure the project
print_status "Configuring the project..."
cmake -G"$GENERATOR" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    ..

if [ $? -eq 0 ]; then
    print_success "Configuration completed successfully"
else
    print_error "Configuration failed!"
    exit 1
fi

# Build the project
print_status "Building the project..."
$BUILD_TOOL

if [ $? -eq 0 ]; then
    print_success "Build completed successfully"
else
    print_error "Build failed!"
    exit 1
fi

# Run tests
print_status "Running integration tests..."
if [ -f "test_integration" ]; then
    ./test_integration --verbose
    if [ $? -eq 0 ]; then
        print_success "All tests passed!"
    else
        print_warning "Some tests failed, but build is complete"
    fi
else
    print_warning "Integration tests not built"
fi

echo
echo "════════════════════════════════════════════════════════════════"
echo "                        Build Complete!                         "
echo "════════════════════════════════════════════════════════════════"
echo
print_success "Built executables:"
echo "  ./kem_demo          - Key Encapsulation Mechanism demo"
echo "  ./sig_demo          - Digital Signature demo"
echo "  ./hybrid_demo       - Hybrid cryptography demo"
echo "  ./benchmark         - Performance benchmarks"
echo "  ./simple_kem        - Simple KEM example"
echo "  ./simple_sig        - Simple signature example"
echo "  ./test_integration  - Integration tests"
echo
print_status "Try running: ./kem_demo --help"
print_status "Or start with: ./simple_kem"
echo