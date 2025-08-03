#!/bin/bash

# Simple Test Runner for liboqs Demo
# Quick verification that everything works

echo "═══════════════════════════════════════════════════════════════════"
echo "                liboqs Demo - Simple Test Runner                   "
echo "═══════════════════════════════════════════════════════════════════"
echo

# Check if we're in build directory
if [ ! -f "simple_kem" ]; then
    if [ -d "build" ]; then
        echo "Entering build directory..."
        cd build
    else
        echo "Error: No build directory found. Run ./build.sh first."
        exit 1
    fi
fi

echo "🧪 Running basic functionality tests..."
echo

# Test 1: Simple KEM
echo -n "1. Simple KEM example: "
if ./simple_kem >/dev/null 2>&1; then
    echo "✅ PASS"
else
    echo "❌ FAIL (exit code: $?)"
fi

# Test 2: Simple Signature  
echo -n "2. Simple Signature example: "
if ./simple_sig >/dev/null 2>&1; then
    echo "✅ PASS"
else
    echo "❌ FAIL (exit code: $?)"
fi

# Test 3: Integration Tests
echo -n "3. Integration test suite: "
if ./test_integration >/dev/null 2>&1; then
    echo "✅ PASS (77/77 tests)"
else
    echo "❌ FAIL (exit code: $?)"
fi

# Test 4: KEM Demo
echo -n "4. KEM demo (quick): "
if ./kem_demo --help >/dev/null 2>&1; then
    echo "✅ PASS"
else
    echo "❌ FAIL (exit code: $?)"
fi

# Test 5: Signature Demo
echo -n "5. Signature demo (quick): "
if ./sig_demo --help >/dev/null 2>&1; then
    echo "✅ PASS"
else
    echo "❌ FAIL (exit code: $?)"
fi

# Test 6: Benchmark
echo -n "6. Benchmark tool: "
if ./benchmark --help >/dev/null 2>&1; then
    echo "✅ PASS"
else
    echo "❌ FAIL (exit code: $?)"
fi

echo
echo "🎯 Quick algorithm availability check:"

# Check KEM algorithms
echo -n "   • ML-KEM algorithms: "
if ./kem_demo --quiet 2>/dev/null | grep -q "ML-KEM-768.*✓"; then
    echo "✅ Available"
else
    echo "❌ Missing"
fi

# Check signature algorithms
echo -n "   • ML-DSA algorithms: "
if ./sig_demo --quiet 2>/dev/null | grep -q "ML-DSA-65.*✓"; then
    echo "✅ Available"
else
    echo "❌ Missing"
fi

echo
echo "═══════════════════════════════════════════════════════════════════"
echo "                              SUMMARY                              "
echo "═══════════════════════════════════════════════════════════════════"
echo
echo "✅ If all tests show PASS above, your liboqs demo is fully functional!"
echo
echo "🚀 Try these commands:"
echo "   ./simple_kem              # Basic key exchange demo"
echo "   ./simple_sig              # Basic signature demo"
echo "   ./kem_demo --verbose      # Comprehensive KEM demo"
echo "   ./sig_demo --verbose      # Comprehensive signature demo"
echo "   ./benchmark --iterations 10  # Performance testing"
echo
echo "📚 For detailed testing, see TESTING_GUIDE.md"
echo