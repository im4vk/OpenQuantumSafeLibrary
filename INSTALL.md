# Installation Guide for liboqs Demo

This guide will help you install liboqs and build the demonstration project.

## 🔧 Prerequisites

### System Requirements
- **Operating System**: Linux, macOS, or Windows
- **Compiler**: GCC 7+, Clang 9+, or MSVC 2019+
- **CMake**: Version 3.10 or higher
- **Build System**: Ninja (recommended) or Make

### Installing Prerequisites

#### Ubuntu/Debian
```bash
sudo apt update
sudo apt install build-essential cmake ninja-build pkg-config
```

#### macOS
```bash
# Install Homebrew if not already installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install build tools
brew install cmake ninja pkg-config
```

#### Windows
1. Install Visual Studio 2019 or later with C++ development tools
2. Install CMake from https://cmake.org/download/
3. Install vcpkg for package management (optional)

## 📦 Installing liboqs

### Option 1: Package Manager (Recommended)

#### Ubuntu/Debian
```bash
sudo apt update
sudo apt install liboqs-dev
```

#### macOS (Homebrew)
```bash
brew install liboqs
```

#### Windows (vcpkg)
```bash
vcpkg install liboqs
```

### Option 2: Build from Source

This method gives you the latest version and full control over build options.

```bash
# Clone the repository
git clone https://github.com/open-quantum-safe/liboqs.git
cd liboqs

# Create build directory
mkdir build && cd build

# Configure (adjust CMAKE_INSTALL_PREFIX as needed)
cmake -GNinja -DCMAKE_INSTALL_PREFIX=/usr/local ..

# Build (this may take 10-30 minutes)
ninja

# Install (may require sudo on Linux/macOS)
sudo ninja install

# Update library cache (Linux only)
sudo ldconfig
```

#### Build Options

You can customize the liboqs build with various options:

```bash
# Enable specific algorithm families
cmake -GNinja \
    -DOQS_ENABLE_KEM_ML_KEM=ON \
    -DOQS_ENABLE_SIG_ML_DSA=ON \
    -DOQS_ENABLE_SIG_SPHINCS=ON \
    -DCMAKE_INSTALL_PREFIX=/usr/local \
    ..

# Enable optimizations (requires compatible CPU)
cmake -GNinja \
    -DOQS_USE_AVX2_INSTRUCTIONS=ON \
    -DOQS_USE_AVX512_INSTRUCTIONS=ON \
    -DCMAKE_BUILD_TYPE=Release \
    ..
```

## 🚀 Building the Demo Project

### Quick Build

```bash
cd liboqs-demo
./build.sh
```

The build script will:
1. Check for liboqs installation
2. Configure the project
3. Build all executables
4. Run integration tests

### Manual Build

If you prefer manual control:

```bash
cd liboqs-demo
mkdir build && cd build

# Configure
cmake -GNinja -DCMAKE_BUILD_TYPE=Release ..

# Build
ninja

# Test
./test_integration
```

## 🧪 Verification

After building, verify everything works:

```bash
cd build

# Run simple examples
./simple_kem
./simple_sig

# Run comprehensive demos
./kem_demo --verbose
./sig_demo --verbose
./hybrid_demo

# Run performance benchmarks
./benchmark --iterations 100
```

## 🐛 Troubleshooting

### Common Issues

#### "liboqs not found"
```bash
# Check if liboqs is properly installed
pkg-config --exists liboqs && echo "Found" || echo "Not found"

# Check version
pkg-config --modversion liboqs

# Check library paths
pkg-config --libs liboqs
```

#### CMake can't find liboqs
```bash
# Set PKG_CONFIG_PATH if liboqs is in a non-standard location
export PKG_CONFIG_PATH="/usr/local/lib/pkgconfig:$PKG_CONFIG_PATH"

# Or specify paths manually
cmake -DCMAKE_PREFIX_PATH="/usr/local" ..
```

#### Build errors on macOS
```bash
# Install command line tools
xcode-select --install

# Use Homebrew's compiler
export CC=/usr/bin/clang
export CXX=/usr/bin/clang++
```

#### Permission denied during installation
```bash
# Use sudo for system-wide installation
sudo ninja install

# Or install to user directory
cmake -DCMAKE_INSTALL_PREFIX="$HOME/.local" ..
```

### Performance Issues

If algorithms are very slow:
1. Make sure you built liboqs with optimizations (`-DCMAKE_BUILD_TYPE=Release`)
2. Enable CPU-specific optimizations (`-DOQS_USE_AVX2_INSTRUCTIONS=ON`)
3. Check that you're not running in a virtual machine without hardware acceleration

### Algorithm Availability

If some algorithms are missing:
```bash
# Check what's available in your build
./test_integration --verbose

# Rebuild liboqs with more algorithms
cd /path/to/liboqs/build
cmake -DOQS_ENABLE_KEM_CLASSIC_MCELIECE=ON -DOQS_ENABLE_SIG_FALCON=ON ..
ninja && sudo ninja install
```

## 📚 Next Steps

1. **Explore Examples**: Start with `simple_kem` and `simple_sig`
2. **Read Documentation**: Check the main README.md for detailed explanations
3. **Run Benchmarks**: Use `benchmark` to understand performance characteristics
4. **Experiment**: Modify the code to test different algorithms and parameters
5. **Integration**: Use the patterns shown here in your own applications

## 🔗 Additional Resources

- [liboqs Documentation](https://github.com/open-quantum-safe/liboqs/wiki)
- [Open Quantum Safe Website](https://openquantumsafe.org/)
- [NIST Post-Quantum Standards](https://csrc.nist.gov/projects/post-quantum-cryptography)
- [Algorithm Specifications](https://github.com/open-quantum-safe/liboqs/tree/main/docs/algorithms)

## 💡 Tips for Development

1. **Use Debug Builds**: During development, use `-DCMAKE_BUILD_TYPE=Debug` for better error messages
2. **Memory Checking**: Run with valgrind on Linux to check for memory leaks
3. **Cross-Platform**: Test on multiple platforms if deploying widely
4. **Algorithm Selection**: Choose algorithms based on your specific security/performance requirements
5. **Future-Proofing**: Design your code to easily switch algorithms as standards evolve