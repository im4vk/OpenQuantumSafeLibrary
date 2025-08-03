# liboqs Demo Project - Complete Testing Guide

This comprehensive guide documents all testing procedures, commands, and verification steps for the liboqs demo project.

## 📋 **Table of Contents**

1. [Prerequisites](#prerequisites)
2. [Build Verification](#build-verification)
3. [Simple Examples Testing](#simple-examples-testing)
4. [Comprehensive Demo Testing](#comprehensive-demo-testing)
5. [Integration Testing](#integration-testing)
6. [Performance Testing](#performance-testing)
7. [Error Handling Testing](#error-handling-testing)
8. [Final Verification](#final-verification)
9. [Expected Results](#expected-results)
10. [Troubleshooting](#troubleshooting)

## 🔧 **Prerequisites**

### System Requirements
- **Operating System**: macOS, Linux, or Windows
- **liboqs**: Version 0.14.0 or later
- **OpenSSL**: Version 3.x
- **Build Tools**: CMake 3.10+, Ninja or Make

### Verification Commands
```bash
# Check liboqs installation
pkg-config --exists liboqs && echo "liboqs found" || echo "liboqs NOT found"
pkg-config --modversion liboqs

# Check OpenSSL
pkg-config --libs openssl

# Check build tools
cmake --version
ninja --version || make --version
```

## 🏗️ **Build Verification**

### Step 1: Clean Build
```bash
cd liboqs-demo
rm -rf build
./build.sh
```

**Expected Output:**
- Configuration successful
- Build completed without errors
- 77/77 integration tests passed
- All executables created

### Step 2: Verify Build Artifacts
```bash
cd build
ls -la
```

**Expected Files:**
- `simple_kem` - Simple KEM example
- `simple_sig` - Simple signature example  
- `kem_demo` - Comprehensive KEM demo
- `sig_demo` - Comprehensive signature demo
- `hybrid_demo` - Hybrid cryptography demo
- `benchmark` - Performance benchmarking tool
- `test_integration` - Integration test suite

### Step 3: Check Executable Properties
```bash
file simple_kem simple_sig kem_demo sig_demo hybrid_demo benchmark test_integration
```

**Expected Output:**
- All files should be "executable" for your architecture
- On macOS: "Mach-O 64-bit executable arm64" or "x86_64"
- On Linux: "ELF 64-bit LSB executable"

## 🚀 **Simple Examples Testing**

### Test 1: Simple KEM Example
```bash
echo "=== TESTING SIMPLE_KEM ==="
./simple_kem
echo "Exit code: $?"
```

**Expected Results:**
- Algorithm: ML-KEM-768
- Key sizes displayed correctly
- All steps complete successfully
- Shared secrets match
- Exit code: 0

### Test 2: Simple Signature Example
```bash
echo "=== TESTING SIMPLE_SIG ==="
./simple_sig
echo "Exit code: $?"
```

**Expected Results:**
- Algorithm: ML-DSA-65
- Key generation, signing, verification successful
- Tampered message correctly rejected
- Wrong public key correctly rejected
- Exit code: 0

## 🎯 **Comprehensive Demo Testing**

### Test 3: KEM Demo
```bash
echo "=== TESTING KEM_DEMO ==="
./kem_demo --help
./kem_demo --quiet
echo "Exit code: $?"
```

**Expected Results:**
- Help message displays correctly
- 7 KEM algorithms tested successfully:
  - ML-KEM-512, ML-KEM-768, ML-KEM-1024
  - Classic-McEliece-348864, Classic-McEliece-460896
  - BIKE-L1, BIKE-L3
- All key exchanges successful
- Performance measurements shown
- Hybrid demonstration works
- Exit code: 0

### Test 4: Signature Demo
```bash
echo "=== TESTING SIG_DEMO ==="
./sig_demo --help
./sig_demo --quiet
echo "Exit code: $?"
```

**Expected Results:**
- Help message displays correctly
- 5 signature algorithms tested successfully:
  - ML-DSA-44, ML-DSA-65, ML-DSA-87
  - Falcon-512, Falcon-1024
- 3 SLH-DSA algorithms marked as disabled (expected)
- Multiple message types tested
- Tamper detection working
- Multi-signature scenario successful
- Exit code: 0

### Test 5: Hybrid Demo
```bash
echo "=== TESTING HYBRID_DEMO ==="
./hybrid_demo --help
./hybrid_demo --quiet
echo "Exit code: $?"
```

**Expected Results:**
- Help message displays correctly
- Hybrid signature demonstration
- Migration strategy explained
- Timeline recommendations provided
- Exit code: 0

## 🧪 **Integration Testing**

### Test 6: Integration Test Suite
```bash
echo "=== TESTING INTEGRATION_TEST ==="
./test_integration --verbose
echo "Exit code: $?"
```

**Expected Results:**
- 77 total tests
- 77 tests passed
- 0 tests failed
- All algorithms properly initialized
- Memory management stable
- Error conditions handled correctly
- Exit code: 0

## ⚡ **Performance Testing**

### Test 7: Benchmark Suite
```bash
echo "=== TESTING BENCHMARK ==="
./benchmark --help
./benchmark --iterations 10
echo "Exit code: $?"
```

**Expected Results:**
- Help message displays correctly
- Performance tables for KEM and signature algorithms
- Timing measurements in milliseconds
- Size information in bytes
- Comparison with classical algorithms
- Security level analysis
- Exit code: 0

## 🛡️ **Error Handling Testing**

### Test 8: Command Line Options
```bash
echo "=== TESTING ERROR CONDITIONS ==="

# Test help functionality
for exe in simple_kem simple_sig kem_demo sig_demo hybrid_demo benchmark test_integration; do
    echo "Testing $exe help..."
    ./$exe --help >/dev/null 2>&1 && echo "✓ $exe: Help OK" || echo "✗ $exe: Help failed"
done

# Test invalid options (should handle gracefully)
./kem_demo --invalid-option 2>&1 | head -3

# Test quiet mode
./hybrid_demo --quiet >/dev/null && echo "✓ Quiet mode works"
```

**Expected Results:**
- All executables should show help correctly
- Invalid options handled gracefully
- Quiet mode suppresses output

### Test 9: Exit Code Verification
```bash
echo "=== TESTING EXIT CODES ==="

# Test simple examples
for exe in simple_kem simple_sig; do
    echo -n "Testing $exe exit code: "
    ./$exe >/dev/null 2>&1
    echo $?
done

# Test integration tests
echo -n "Testing test_integration exit code: "
./test_integration >/dev/null 2>&1
echo $?
```

**Expected Results:**
- simple_kem: Exit code 0
- simple_sig: Exit code 0
- test_integration: Exit code 0

## ✅ **Final Verification**

### Test 10: Complete System Check
```bash
echo "=== FINAL VERIFICATION ==="

# Count build artifacts
echo "Build artifacts:"
ls -la lib* *.* 2>/dev/null | wc -l
echo "Total files present"

# Verify executable permissions
echo "Executable permissions:"
file simple_* *_demo benchmark test_integration | grep -c "executable"
echo "Executables confirmed"

# Quick functionality test
echo "Quick functionality test:"
./simple_kem >/dev/null && echo "✓ KEM working"
./simple_sig >/dev/null && echo "✓ Signatures working"
./test_integration >/dev/null && echo "✓ Integration tests passing"
```

**Expected Results:**
- 7 total files present
- 7 executables confirmed
- All quick tests pass

## 📊 **Expected Results Summary**

### Algorithms That Should Work
| Type | Algorithm | Status | Notes |
|------|-----------|--------|-------|
| KEM | ML-KEM-512 | ✅ Working | Fast, Level 1 security |
| KEM | ML-KEM-768 | ✅ Working | Recommended, Level 3 security |
| KEM | ML-KEM-1024 | ✅ Working | High security, Level 5 |
| KEM | Classic-McEliece-348864 | ✅ Working | Slow keygen, very secure |
| KEM | Classic-McEliece-460896 | ✅ Working | Slower keygen, higher security |
| KEM | BIKE-L1 | ✅ Working | Moderate performance |
| KEM | BIKE-L3 | ✅ Working | Higher security level |
| Signature | ML-DSA-44 | ✅ Working | Fast, Level 1 security |
| Signature | ML-DSA-65 | ✅ Working | Recommended, Level 3 security |
| Signature | ML-DSA-87 | ✅ Working | High security, Level 5 |
| Signature | Falcon-512 | ✅ Working | Compact signatures |
| Signature | Falcon-1024 | ✅ Working | Compact, higher security |

### Algorithms That Are Disabled (Expected)
| Type | Algorithm | Status | Notes |
|------|-----------|--------|-------|
| Signature | SLH-DSA-SHAKE-128f | ⚠️ Disabled | Not enabled in this build |
| Signature | SLH-DSA-SHAKE-192f | ⚠️ Disabled | Not enabled in this build |
| Signature | SLH-DSA-SHAKE-256f | ⚠️ Disabled | Not enabled in this build |

### Performance Expectations
| Algorithm Family | Key Generation | Operation | Verification |
|------------------|----------------|-----------|--------------|
| ML-KEM | Very Fast (~0.01-0.5ms) | Very Fast (~0.01-0.05ms) | Very Fast (~0.01-0.05ms) |
| Classic McEliece | Very Slow (~100-700ms) | Fast (~0.05-0.15ms) | Slow (~15-60ms) |
| BIKE | Moderate (~5-25ms) | Fast (~0.3-1ms) | Moderate (~5-20ms) |
| ML-DSA | Fast (~0.05-0.2ms) | Fast (~0.2-0.8ms) | Fast (~0.05-0.2ms) |
| Falcon | Slow (~4-30ms) | Fast (~0.1-0.8ms) | Very Fast (~0.02-0.2ms) |

## 🔧 **Troubleshooting**

### Common Issues and Solutions

#### 1. Build Failures
```bash
# If build fails, check dependencies
pkg-config --exists liboqs openssl || echo "Missing dependencies"

# Clean rebuild
rm -rf build
./build.sh
```

#### 2. OpenSSL Linking Errors
```bash
# Verify OpenSSL is properly linked
pkg-config --libs openssl

# On macOS with Homebrew
export PKG_CONFIG_PATH="/opt/homebrew/lib/pkgconfig:$PKG_CONFIG_PATH"
```

#### 3. Algorithm Not Available
- **SLH-DSA algorithms disabled**: This is expected - they're not enabled in most builds
- **Other algorithms missing**: Check liboqs build configuration

#### 4. Performance Issues
- **Very slow Classic McEliece**: This is expected due to large key generation
- **Timeouts**: Use smaller iteration counts for benchmarks

#### 5. Exit Code Issues
- **Non-zero exit codes**: Check error messages in output
- **simple_sig returning 1**: Ensure you have the fixed version

### Quick Diagnostic Commands
```bash
# Check system info
uname -a
pkg-config --modversion liboqs
cmake --version

# Check executable status
ls -la simple_* *_demo benchmark test_integration
file simple_kem

# Test basic functionality
./simple_kem 2>&1 | head -10
```

## 📝 **Test Execution Checklist**

Use this checklist to ensure complete testing:

- [ ] Prerequisites verified
- [ ] Clean build successful
- [ ] All 7 executables present
- [ ] simple_kem works (exit code 0)
- [ ] simple_sig works (exit code 0)
- [ ] kem_demo works with all 7 algorithms
- [ ] sig_demo works with 5 algorithms (3 disabled expected)
- [ ] hybrid_demo shows migration strategy
- [ ] benchmark generates performance tables
- [ ] test_integration: 77/77 tests pass
- [ ] Help commands work for all executables
- [ ] Error conditions handled gracefully
- [ ] Exit codes correct

## 🎯 **Success Criteria**

The liboqs demo project is functioning correctly if:

1. ✅ **All builds complete** without critical errors
2. ✅ **Integration tests pass** 77/77 (100%)
3. ✅ **Simple examples work** with exit code 0
4. ✅ **12+ algorithms functional** (7 KEM + 5 Signature)
5. ✅ **Performance data generated** for all algorithms
6. ✅ **Educational content displays** properly
7. ✅ **Error handling works** gracefully
8. ✅ **Memory management stable** (no crashes)

## 📚 **Additional Resources**

- **Main Documentation**: [README.md](README.md)
- **Installation Guide**: [INSTALL.md](INSTALL.md)
- **liboqs Project**: https://github.com/open-quantum-safe/liboqs
- **NIST Standards**: https://csrc.nist.gov/projects/post-quantum-cryptography

---

**Generated**: From comprehensive end-to-end testing of liboqs demo project  
**Version**: 1.0.0  
**Last Updated**: Testing completion date

This guide ensures reproducible testing and verification of all liboqs demo functionality.