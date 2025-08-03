#!/bin/bash

# liboqs Demo Project - Complete Test Runner
# This script runs all the tests documented in TESTING_GUIDE.md

# Note: No set -e here as we want to handle test failures gracefully

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Test counters
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

# Function to print colored output
print_test() {
    echo -e "${BLUE}[TEST $1]${NC} $2"
}

print_success() {
    echo -e "${GREEN}[PASS]${NC} $1"
    ((PASSED_TESTS++))
}

print_failure() {
    echo -e "${RED}[FAIL]${NC} $1"
    ((FAILED_TESTS++))
}

print_info() {
    echo -e "${CYAN}[INFO]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARN]${NC} $1"
}

# Function to run a test
run_test() {
    ((TOTAL_TESTS++))
    local test_name="$1"
    local test_command="$2"
    local expected_exit_code="${3:-0}"
    
    print_test "$TOTAL_TESTS" "$test_name"
    
    # Run command and capture exit code
    eval "$test_command" >/dev/null 2>&1
    local actual_exit_code=$?
    
    if [ $actual_exit_code -eq $expected_exit_code ]; then
        print_success "$test_name"
        return 0
    else
        print_failure "$test_name (exit code: $actual_exit_code, expected: $expected_exit_code)"
        return 1
    fi
}

# Function to run test with output check
run_test_with_output() {
    ((TOTAL_TESTS++))
    local test_name="$1"
    local test_command="$2"
    local expected_pattern="$3"
    
    print_test "$TOTAL_TESTS" "$test_name"
    
    local output
    if output=$(eval "$test_command" 2>&1); then
        if echo "$output" | grep -q "$expected_pattern"; then
            print_success "$test_name"
            return 0
        else
            print_failure "$test_name (pattern '$expected_pattern' not found)"
            return 1
        fi
    else
        print_failure "$test_name (command failed)"
        return 1
    fi
}

# Print header
echo "═══════════════════════════════════════════════════════════════════"
echo "                liboqs Demo Project - Complete Test Suite           "
echo "═══════════════════════════════════════════════════════════════════"
echo

# Check if we're in the right directory
if [ ! -f "build.sh" ]; then
    print_failure "Error: Must be run from liboqs-demo directory"
    echo "Please cd to the liboqs-demo directory and run: ./run_all_tests.sh"
    exit 1
fi

# Check if build directory exists
if [ ! -d "build" ]; then
    print_info "Build directory not found. Running build first..."
    if ./build.sh; then
        print_success "Build completed"
    else
        print_failure "Build failed"
        exit 1
    fi
fi

cd build

print_info "Starting comprehensive test suite..."
echo

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 1: Build Verification"
# ═══════════════════════════════════════════════════════════════════

run_test "Build artifacts present" "test -f simple_kem && test -f simple_sig && test -f kem_demo && test -f sig_demo && test -f hybrid_demo && test -f benchmark && test -f test_integration"

run_test "Executables have correct permissions" "test -x simple_kem"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 2: Simple Examples"
# ═══════════════════════════════════════════════════════════════════

run_test "Simple KEM example" "./simple_kem"

run_test "Simple Signature example" "./simple_sig"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 3: Help System"
# ═══════════════════════════════════════════════════════════════════

run_test "KEM demo help" "./kem_demo --help"

run_test "Signature demo help" "./sig_demo --help"

run_test "Hybrid demo help" "./hybrid_demo --help"

run_test "Benchmark help" "./benchmark --help"

run_test "Integration test help" "./test_integration --help"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 4: Integration Testing"
# ═══════════════════════════════════════════════════════════════════

run_test_with_output "Integration test suite" "./test_integration" "All tests passed"

run_test_with_output "Integration test count" "./test_integration" "77"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 5: Algorithm Availability"
# ═══════════════════════════════════════════════════════════════════

run_test_with_output "ML-KEM algorithms available" "./kem_demo --quiet" "ML-KEM-512.*✓"

run_test_with_output "Classic McEliece available" "./kem_demo --quiet" "Classic-McEliece.*✓"

run_test_with_output "BIKE algorithms available" "./kem_demo --quiet" "BIKE-L1.*✓"

run_test_with_output "ML-DSA algorithms available" "./sig_demo --quiet" "ML-DSA-44.*✓"

run_test_with_output "Falcon algorithms available" "./sig_demo --quiet" "Falcon-512.*✓"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 6: Functionality Testing"
# ═══════════════════════════════════════════════════════════════════

run_test "KEM demo execution" "./kem_demo --quiet"

run_test "Signature demo execution" "./sig_demo --quiet"

run_test "Hybrid demo execution" "./hybrid_demo --quiet"

run_test "Benchmark execution" "./benchmark --iterations 3"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 7: Performance Verification"
# ═══════════════════════════════════════════════════════════════════

run_test_with_output "Performance tables generated" "./benchmark --iterations 3" "Performance Results"

run_test_with_output "Security analysis present" "./benchmark --iterations 3" "NIST Security Level"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 8: Error Handling"
# ═══════════════════════════════════════════════════════════════════

run_test "Quiet mode functioning" "./kem_demo --quiet >/dev/null"

run_test "Verbose mode functioning" "./test_integration --verbose"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 9: Educational Content"
# ═══════════════════════════════════════════════════════════════════

run_test_with_output "Algorithm information displayed" "./kem_demo --quiet" "Algorithm:"

run_test_with_output "Performance insights provided" "./kem_demo --quiet" "Key takeaways:"

run_test_with_output "Migration guidance present" "./hybrid_demo --quiet" "Migration Strategy"

run_test_with_output "Multi-signature demo" "./sig_demo --quiet" "Multi-Signature"

# ═══════════════════════════════════════════════════════════════════
print_info "PHASE 10: Final Verification"
# ═══════════════════════════════════════════════════════════════════

# Count total algorithms working
WORKING_ALGORITHMS=0

# KEM algorithms
for alg in "ML-KEM-512" "ML-KEM-768" "ML-KEM-1024" "Classic-McEliece-348864" "Classic-McEliece-460896" "BIKE-L1" "BIKE-L3"; do
    if ./kem_demo --quiet 2>&1 | grep -q "$alg.*✓"; then
        ((WORKING_ALGORITHMS++))
    fi
done

# Signature algorithms  
for alg in "ML-DSA-44" "ML-DSA-65" "ML-DSA-87" "Falcon-512" "Falcon-1024"; do
    if ./sig_demo --quiet 2>&1 | grep -q "$alg.*✓"; then
        ((WORKING_ALGORITHMS++))
    fi
done

if [ $WORKING_ALGORITHMS -ge 12 ]; then
    print_success "Algorithm coverage ($WORKING_ALGORITHMS algorithms working)"
    ((PASSED_TESTS++))
else
    print_failure "Algorithm coverage (only $WORKING_ALGORITHMS algorithms working, expected 12+)"
    ((FAILED_TESTS++))
fi
((TOTAL_TESTS++))

# Print final results
echo
echo "═══════════════════════════════════════════════════════════════════"
echo "                           TEST RESULTS                            "
echo "═══════════════════════════════════════════════════════════════════"
echo
printf "Total Tests:    %s%d%s\n" "$BLUE" "$TOTAL_TESTS" "$NC"
printf "Passed:         %s%d%s\n" "$GREEN" "$PASSED_TESTS" "$NC"
printf "Failed:         %s%d%s\n" "$RED" "$FAILED_TESTS" "$NC"

if [ $FAILED_TESTS -eq 0 ]; then
    echo
    printf "%s🎉 ALL TESTS PASSED! liboqs demo is 100%% functional! 🎉%s\n" "$GREEN" "$NC"
    echo
    printf "%sQuick Start:%s\n" "$CYAN" "$NC"
    echo "  ./simple_kem          # Try basic key exchange"
    echo "  ./simple_sig          # Try basic signatures"  
    echo "  ./kem_demo --help     # Explore KEM options"
    echo "  ./sig_demo --help     # Explore signature options"
    echo "  ./benchmark --help    # Run performance tests"
    echo
    exit 0
else
    echo
    printf "%s❌ SOME TESTS FAILED! Check the output above for details.%s\n" "$RED" "$NC"
    echo
    printf "%sTroubleshooting:%s\n" "$YELLOW" "$NC"
    echo "  1. Check TESTING_GUIDE.md for detailed diagnostics"
    echo "  2. Verify liboqs installation: pkg-config --modversion liboqs"
    echo "  3. Rebuild project: cd .. && rm -rf build && ./build.sh"
    echo "  4. Check system dependencies"
    echo
    exit 1
fi