# liboqs Demo Project

A comprehensive demonstration of the liboqs (Open Quantum Safe) library showcasing post-quantum cryptographic algorithms.

## 🔐 Overview

This project demonstrates practical usage of liboqs for:
- **Key Encapsulation Mechanisms (KEM)** - Quantum-safe key exchange
- **Digital Signatures** - Quantum-resistant authentication
- **Hybrid Cryptography** - Combining classical and post-quantum algorithms
- **Performance Benchmarking** - Comparing different algorithms

## 📚 Algorithms Demonstrated

### Key Encapsulation Mechanisms
- **ML-KEM (Kyber)** - NIST standardized lattice-based KEM
- **Classic McEliece** - Code-based cryptography
- **BIKE** - Alternative code-based approach

### Digital Signatures  
- **ML-DSA (Dilithium)** - NIST standardized lattice-based signatures
- **SLH-DSA (SPHINCS+)** - Hash-based signatures
- **FALCON** - Compact lattice-based signatures

## 🚀 Quick Start

### Prerequisites

1. **Install liboqs**:
   ```bash
   # Ubuntu/Debian
   sudo apt-get update
   sudo apt-get install liboqs-dev
   
   # macOS (Homebrew)
   brew install liboqs
   
   # Or build from source
   git clone https://github.com/open-quantum-safe/liboqs.git
   cd liboqs
   mkdir build && cd build
   cmake -GNinja -DCMAKE_INSTALL_PREFIX=/usr/local ..
   ninja
   sudo ninja install
   ```

2. **Build the demo**:
   ```bash
   cd liboqs-demo
   mkdir build && cd build
   cmake ..
   make
   ```

3. **Run examples**:
   ```bash
   # Basic KEM demo
   ./kem_demo
   
   # Digital signature demo  
   ./sig_demo
   
   # Hybrid cryptography demo
   ./hybrid_demo
   
   # Performance benchmarks
   ./benchmark
   ```

## 📁 Project Structure

```
liboqs-demo/
├── src/
│   ├── kem_demo.c           # Key encapsulation examples
│   ├── sig_demo.c           # Digital signature examples  
│   ├── hybrid_demo.c        # Hybrid cryptography
│   ├── benchmark.c          # Performance testing
│   └── utils.c              # Helper functions
├── include/
│   └── demo_utils.h         # Common utilities
├── examples/
│   ├── simple_kem.c         # Minimal KEM example
│   └── simple_sig.c         # Minimal signature example
├── tests/
│   └── test_integration.c   # Integration tests
├── CMakeLists.txt
└── README.md
```

## 🔬 Key Features

- **Production-Ready**: Uses official liboqs implementations
- **Security Focus**: Constant-time, side-channel resistant code
- **Performance Optimized**: Leverages assembly optimizations
- **Cross-Platform**: Linux, macOS, Windows support
- **Educational**: Well-commented code with explanations

## ⚠️ Important Notes

- This demonstrates **production-grade** post-quantum cryptography
- All algorithms are **NIST-standardized** or candidates
- Code includes **proper error handling** and **memory management**
- Suitable for **real-world applications** with proper key management

## 📖 Learning Objectives

1. Understand **liboqs API** usage patterns
2. Compare **performance characteristics** of different algorithms
3. Learn **hybrid cryptography** implementation
4. Explore **migration strategies** from classical to post-quantum crypto
5. Practice **secure coding** with quantum-resistant algorithms

## 🔗 Resources

- [liboqs GitHub](https://github.com/open-quantum-safe/liboqs)
- [Open Quantum Safe](https://openquantumsafe.org/)
- [NIST Post-Quantum Standards](https://csrc.nist.gov/projects/post-quantum-cryptography)
- [Post-Quantum Cryptography Alliance](https://pqcalliance.org/)

## 📄 License

MIT License - See LICENSE file for details.