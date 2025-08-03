## 🔐 **Post-Quantum Cryptographic Algorithms Explained**

Based on your demo output, here are the algorithms and what they are:

## 📝 **Digital Signature Algorithms**

### ✅ **ML-DSA Family (3 algorithms)**
- **ML-DSA-44, ML-DSA-65, ML-DSA-87**
- **What it is**: Module-Lattice-Based Digital Signature Algorithm (formerly Dilithium)
- **How it works**: Uses lattice-based mathematics with "modules" over polynomial rings
- **Security**: NIST security levels 2, 3, and 5 respectively
- **Performance**: Very fast signing/verification (~0.1-0.8ms)
- **Key sizes**: Moderate (1-5KB keys, 2-5KB signatures)
- **Status**: **NIST standardized** ✅

### ✅ **Falcon Family (2 algorithms)**
- **Falcon-512, Falcon-1024**  
- **What it is**: Fast-Fourier lattice-based signatures
- **How it works**: Uses NTRU lattices with Gaussian sampling
- **Security**: NIST security levels 1 and 5
- **Performance**: Slower key generation (~5-15ms), fast signing (~0.1-0.3ms)
- **Key sizes**: **Compact signatures** (655-1267 bytes) - smallest!
- **Status**: **NIST standardized** ✅

### ⚠️ **SLH-DSA Family (3 algorithms - disabled)**
- **SLH-DSA-SHAKE-128f/192f/256f**
- **What it is**: Stateless Hash-based signatures (formerly SPHINCS+)
- **How it works**: Based on hash functions and Merkle trees
- **Security**: Only relies on hash function security
- **Performance**: **Very slow** (hundreds of ms for operations)
- **Key sizes**: **Very large signatures** (8-50KB)
- **Status**: **NIST standardized** but often disabled due to performance ✅

## 🔑 **Key Encapsulation Mechanisms (KEMs)**

### ✅ **ML-KEM Family (3 algorithms)**
- **ML-KEM-512, ML-KEM-768, ML-KEM-1024**
- **What it is**: Module-Lattice-based Key Encapsulation (formerly Kyber)
- **How it works**: Lattice-based math for establishing shared secrets
- **Security**: NIST security levels 1, 3, and 5
- **Performance**: **Extremely fast** (~0.01-0.3ms for all operations)
- **Key sizes**: Small to moderate (800B-3KB)
- **Status**: **NIST standardized** ✅

### ✅ **Classic McEliece (2 algorithms)**
- **Classic-McEliece-348864, Classic-McEliece-460896**
- **What it is**: Code-based cryptography using error-correcting codes
- **How it works**: Based on decoding random linear codes
- **Security**: Very conservative, well-studied
- **Performance**: **Very slow key generation** (~400-700ms), fast operations
- **Key sizes**: **Massive public keys** (261KB-1.3MB!)
- **Status**: **NIST standardized** ✅

### ✅ **BIKE Family (2 algorithms)**
- **BIKE-L1, BIKE-L3**
- **What it is**: Bit Flipping Key Encapsulation
- **How it works**: QC-MDPC codes (Quasi-Cyclic Moderate Density Parity Check)
- **Security**: NIST security levels 1 and 3
- **Performance**: Moderate (~7-21ms key generation)
- **Key sizes**: Compact (1-6KB)
- **Status**: **Alternative candidate** (not standardized)

## 🏆 **NIST Post-Quantum Cryptography Standards**

| **Standardized (2024)** | **Purpose** | **Best For** |
|-------------------------|-------------|--------------|
| **ML-KEM** | Key Exchange | **General use** - fast & reliable |
| **ML-DSA** | Signatures | **General use** - fast & reliable |
| **SLH-DSA** | Signatures | **Ultra-conservative** scenarios |
| **Falcon** | Signatures | **Bandwidth-limited** applications |

## 🎯 **Which Should You Use?**

- **👑 First Choice**: ML-KEM + ML-DSA (fast, standardized, practical)
- **📱 Small Signatures**: Falcon (when signature size matters)
- **🛡️ Maximum Security**: Classic McEliece (if you can handle huge keys)
- **⚡ Speed Critical**: ML-KEM family (sub-millisecond operations)
- **🔒 Paranoid Security**: SLH-DSA (hash-based, very conservative)

**Bottom line**: Your liboqs demo has **all the important NIST-standardized algorithms** plus some alternatives - it's a comprehensive showcase of the post-quantum cryptography landscape! 🚀