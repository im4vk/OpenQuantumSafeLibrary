# liboqs Demo - Quick Reference

## 🚀 **Instant Testing**

```bash
# Run all tests automatically
./run_all_tests.sh

# Individual component testing
cd build
./simple_kem              # Basic key exchange
./simple_sig              # Basic signatures
./test_integration         # 77 comprehensive tests
```

## 🎯 **Key Commands**

| Purpose | Command | Expected Result |
|---------|---------|-----------------|
| **Build Project** | `./build.sh` | 77/77 tests pass |
| **Run All Tests** | `./run_all_tests.sh` | All tests pass |
| **Quick KEM Test** | `cd build && ./simple_kem` | Exit code 0 |
| **Quick Sig Test** | `cd build && ./simple_sig` | Exit code 0 |
| **Integration Tests** | `cd build && ./test_integration` | 77/77 pass |

## 📊 **Expected Working Algorithms**

### ✅ **KEMs (7 total)**
- ML-KEM-512/768/1024 (fast)
- Classic-McEliece-348864/460896 (slow keygen)  
- BIKE-L1/L3 (moderate)

### ✅ **Signatures (5 total)**
- ML-DSA-44/65/87 (fast)
- Falcon-512/1024 (compact)

### ⚠️ **Expected Disabled (3 total)**
- SLH-DSA-SHAKE-128f/192f/256f (not in build)

## 🔧 **Quick Troubleshooting**

| Issue | Solution |
|-------|----------|
| **Build fails** | Check: `pkg-config --exists liboqs openssl` |
| **Tests fail** | Clean rebuild: `rm -rf build && ./build.sh` |
| **Missing algorithms** | Expected - some disabled in this build |
| **Slow performance** | Normal for Classic McEliece algorithms |

## 📁 **File Structure**

```
liboqs-demo/
├── run_all_tests.sh      # ← RUN THIS for complete testing
├── TESTING_GUIDE.md      # ← Detailed testing procedures
├── QUICK_REFERENCE.md    # ← This file
├── build.sh              # Build script
├── build/                # Build output
│   ├── simple_kem        # Basic examples
│   ├── simple_sig        
│   ├── kem_demo          # Comprehensive demos
│   ├── sig_demo          
│   ├── hybrid_demo       
│   ├── benchmark         # Performance testing
│   └── test_integration  # Test suite
└── src/, examples/, etc. # Source code
```

## ⚡ **One-Liner Verification**

```bash
cd liboqs-demo && ./run_all_tests.sh
```

**Success = All tests pass, exit code 0**

## 🎓 **Demo Highlights**

- **12+ post-quantum algorithms** working
- **77 integration tests** passing  
- **Educational examples** with explanations
- **Performance benchmarks** across algorithms
- **Migration guidance** for real-world adoption
- **Production-quality** code using liboqs

---

**✅ If `./run_all_tests.sh` passes → Everything works perfectly!**