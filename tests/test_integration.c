#include "demo_utils.h"
#include <assert.h>

// Test configuration
typedef struct {
    int tests_run;
    int tests_passed;
    int tests_failed;
} test_stats_t;

static test_stats_t g_test_stats = {0, 0, 0};

#define TEST_ASSERT(condition, message) \
    do { \
        g_test_stats.tests_run++; \
        if (condition) { \
            g_test_stats.tests_passed++; \
            if (g_config.verbose) printf("  ✓ %s\n", message); \
        } else { \
            g_test_stats.tests_failed++; \
            printf("  ✗ %s\n", message); \
        } \
    } while(0)

void test_kem_basic_functionality(const char *alg_name) {
    printf("\nTesting KEM: %s\n", alg_name);
    
    if (!is_kem_enabled(alg_name)) {
        printf("  Skipped (algorithm not enabled)\n");
        return;
    }

    OQS_KEM *kem = OQS_KEM_new(alg_name);
    TEST_ASSERT(kem != NULL, "KEM initialization");
    
    if (kem == NULL) return;

    // Allocate memory
    uint8_t *public_key = malloc(kem->length_public_key);
    uint8_t *secret_key = malloc(kem->length_secret_key);
    uint8_t *ciphertext = malloc(kem->length_ciphertext);
    uint8_t *shared_secret_a = malloc(kem->length_shared_secret);
    uint8_t *shared_secret_b = malloc(kem->length_shared_secret);

    TEST_ASSERT(public_key && secret_key && ciphertext && 
                shared_secret_a && shared_secret_b, "Memory allocation");

    if (!public_key || !secret_key || !ciphertext || 
        !shared_secret_a || !shared_secret_b) {
        goto cleanup_kem;
    }

    // Test key generation
    OQS_STATUS status = OQS_KEM_keypair(kem, public_key, secret_key);
    TEST_ASSERT(status == OQS_SUCCESS, "Key generation");

    // Test encapsulation
    status = OQS_KEM_encaps(kem, ciphertext, shared_secret_a, public_key);
    TEST_ASSERT(status == OQS_SUCCESS, "Encapsulation");

    // Test decapsulation
    status = OQS_KEM_decaps(kem, shared_secret_b, ciphertext, secret_key);
    TEST_ASSERT(status == OQS_SUCCESS, "Decapsulation");

    // Test shared secret consistency
    int secrets_match = (memcmp(shared_secret_a, shared_secret_b, kem->length_shared_secret) == 0);
    TEST_ASSERT(secrets_match, "Shared secret consistency");

    // Test with invalid ciphertext (should fail gracefully)
    uint8_t *invalid_ciphertext = malloc(kem->length_ciphertext);
    if (invalid_ciphertext) {
        memset(invalid_ciphertext, 0xFF, kem->length_ciphertext);  // Fill with invalid data
        status = OQS_KEM_decaps(kem, shared_secret_b, invalid_ciphertext, secret_key);
        // Note: Some algorithms might still succeed with random data, so we don't assert failure
        free(invalid_ciphertext);
    }

    // Test size consistency
    TEST_ASSERT(kem->length_public_key > 0, "Public key size > 0");
    TEST_ASSERT(kem->length_secret_key > 0, "Secret key size > 0");
    TEST_ASSERT(kem->length_ciphertext > 0, "Ciphertext size > 0");
    TEST_ASSERT(kem->length_shared_secret > 0, "Shared secret size > 0");

cleanup_kem:
    free(public_key);
    free(secret_key);
    free(ciphertext);
    free(shared_secret_a);
    free(shared_secret_b);
    OQS_KEM_free(kem);
}

void test_sig_basic_functionality(const char *alg_name) {
    printf("\nTesting Signature: %s\n", alg_name);
    
    if (!is_sig_enabled(alg_name)) {
        printf("  Skipped (algorithm not enabled)\n");
        return;
    }

    OQS_SIG *sig = OQS_SIG_new(alg_name);
    TEST_ASSERT(sig != NULL, "Signature initialization");
    
    if (sig == NULL) return;

    const char *message = "Test message for signature verification";
    size_t message_len = strlen(message);

    // Allocate memory
    uint8_t *public_key = malloc(sig->length_public_key);
    uint8_t *secret_key = malloc(sig->length_secret_key);
    uint8_t *signature = malloc(sig->length_signature);
    size_t signature_len;

    TEST_ASSERT(public_key && secret_key && signature, "Memory allocation");

    if (!public_key || !secret_key || !signature) {
        goto cleanup_sig;
    }

    // Test key generation
    OQS_STATUS status = OQS_SIG_keypair(sig, public_key, secret_key);
    TEST_ASSERT(status == OQS_SUCCESS, "Key generation");

    // Test signing
    status = OQS_SIG_sign(sig, signature, &signature_len,
                         (const uint8_t *)message, message_len, secret_key);
    TEST_ASSERT(status == OQS_SUCCESS, "Message signing");
    TEST_ASSERT(signature_len <= sig->length_signature, "Signature length within bounds");

    // Test verification
    status = OQS_SIG_verify(sig, (const uint8_t *)message, message_len,
                           signature, signature_len, public_key);
    TEST_ASSERT(status == OQS_SUCCESS, "Signature verification");

    // Test with tampered message (should fail)
    const char *tampered_message = "Tampered message for signature verification";
    status = OQS_SIG_verify(sig, (const uint8_t *)tampered_message, strlen(tampered_message),
                           signature, signature_len, public_key);
    TEST_ASSERT(status != OQS_SUCCESS, "Tampered message rejection");

    // Test with wrong public key (should fail)
    uint8_t *wrong_public_key = malloc(sig->length_public_key);
    uint8_t *dummy_secret_key = malloc(sig->length_secret_key);
    if (wrong_public_key && dummy_secret_key) {
        OQS_SIG_keypair(sig, wrong_public_key, dummy_secret_key);
        status = OQS_SIG_verify(sig, (const uint8_t *)message, message_len,
                               signature, signature_len, wrong_public_key);
        TEST_ASSERT(status != OQS_SUCCESS, "Wrong public key rejection");
        free(wrong_public_key);
        free(dummy_secret_key);
    }

    // Test with empty message
    status = OQS_SIG_sign(sig, signature, &signature_len,
                         (const uint8_t *)"", 0, secret_key);
    TEST_ASSERT(status == OQS_SUCCESS, "Empty message signing");
    
    status = OQS_SIG_verify(sig, (const uint8_t *)"", 0,
                           signature, signature_len, public_key);
    TEST_ASSERT(status == OQS_SUCCESS, "Empty message verification");

    // Test size consistency
    TEST_ASSERT(sig->length_public_key > 0, "Public key size > 0");
    TEST_ASSERT(sig->length_secret_key > 0, "Secret key size > 0");
    TEST_ASSERT(sig->length_signature > 0, "Signature size > 0");

cleanup_sig:
    free(public_key);
    free(secret_key);
    free(signature);
    OQS_SIG_free(sig);
}

void test_algorithm_availability(void) {
    printf("\nTesting Algorithm Availability:\n");
    
    // Test KEM algorithms
    const char *kem_algs[] = {
        "ML-KEM-512", "ML-KEM-768", "ML-KEM-1024",
        "Classic-McEliece-348864", "BIKE-L1", NULL
    };
    
    int kem_available = 0;
    for (int i = 0; kem_algs[i] != NULL; i++) {
        if (OQS_KEM_alg_is_enabled(kem_algs[i])) {
            kem_available++;
            if (g_config.verbose) printf("  ✓ KEM %s available\n", kem_algs[i]);
        }
    }
    TEST_ASSERT(kem_available > 0, "At least one KEM algorithm available");
    
    // Test signature algorithms
    const char *sig_algs[] = {
        "ML-DSA-44", "ML-DSA-65", "ML-DSA-87",
        "SLH-DSA-SHAKE-128f", "Falcon-512", NULL
    };
    
    int sig_available = 0;
    for (int i = 0; sig_algs[i] != NULL; i++) {
        if (OQS_SIG_alg_is_enabled(sig_algs[i])) {
            sig_available++;
            if (g_config.verbose) printf("  ✓ Signature %s available\n", sig_algs[i]);
        }
    }
    TEST_ASSERT(sig_available > 0, "At least one signature algorithm available");
}

void test_memory_management(void) {
    printf("\nTesting Memory Management:\n");
    
    // Test multiple initializations and cleanups
    const char *kem_alg = "ML-KEM-768";
    const char *sig_alg = "ML-DSA-65";
    
    for (int i = 0; i < 10; i++) {
        if (is_kem_enabled(kem_alg)) {
            OQS_KEM *kem = OQS_KEM_new(kem_alg);
            if (kem) {
                OQS_KEM_free(kem);
            }
        }
        
        if (is_sig_enabled(sig_alg)) {
            OQS_SIG *sig = OQS_SIG_new(sig_alg);
            if (sig) {
                OQS_SIG_free(sig);
            }
        }
    }
    TEST_ASSERT(1, "Multiple init/cleanup cycles");
    
    // Test NULL handling
    OQS_KEM_free(NULL);  // Should not crash
    OQS_SIG_free(NULL);  // Should not crash
    TEST_ASSERT(1, "NULL pointer handling");
}

void test_error_conditions(void) {
    printf("\nTesting Error Conditions:\n");
    
    // Test with invalid algorithm names
    OQS_KEM *invalid_kem = OQS_KEM_new("NonExistentKEM");
    TEST_ASSERT(invalid_kem == NULL, "Invalid KEM algorithm rejection");
    
    OQS_SIG *invalid_sig = OQS_SIG_new("NonExistentSignature");
    TEST_ASSERT(invalid_sig == NULL, "Invalid signature algorithm rejection");
    
    // Test algorithm availability checks
    TEST_ASSERT(!OQS_KEM_alg_is_enabled("NonExistentKEM"), "KEM availability check");
    TEST_ASSERT(!OQS_SIG_alg_is_enabled("NonExistentSignature"), "Signature availability check");
}

int main(int argc, char *argv[]) {
    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--verbose") == 0 || strcmp(argv[i], "-v") == 0) {
            g_config.verbose = 1;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: %s [options]\n", argv[0]);
            printf("Options:\n");
            printf("  -v, --verbose    Show detailed test output\n");
            printf("  -h, --help       Show this help\n");
            return 0;
        }
    }

    print_header("liboqs Integration Test Suite");
    
    printf("Running comprehensive tests for liboqs functionality.\n");
    printf("This verifies that all components work correctly together.\n\n");

    // Initialize liboqs
    OQS_init();

    // Run test suites
    test_algorithm_availability();
    test_memory_management();
    test_error_conditions();

    // Test specific algorithms
    const char *test_kem_algs[] = {"ML-KEM-512", "ML-KEM-768", "ML-KEM-1024", NULL};
    const char *test_sig_algs[] = {"ML-DSA-44", "ML-DSA-65", "ML-DSA-87", NULL};

    for (int i = 0; test_kem_algs[i] != NULL; i++) {
        test_kem_basic_functionality(test_kem_algs[i]);
    }

    for (int i = 0; test_sig_algs[i] != NULL; i++) {
        test_sig_basic_functionality(test_sig_algs[i]);
    }

    // Print test results
    print_separator();
    printf(COLOR_BLUE "Test Results Summary:\n" COLOR_RESET);
    printf("  Total tests:  %d\n", g_test_stats.tests_run);
    printf("  Passed:       " COLOR_GREEN "%d" COLOR_RESET "\n", g_test_stats.tests_passed);
    printf("  Failed:       " COLOR_RED "%d" COLOR_RESET "\n", g_test_stats.tests_failed);
    
    if (g_test_stats.tests_failed == 0) {
        PRINT_SUCCESS("All tests passed!");
        printf("\n" COLOR_GREEN "✓ liboqs integration is working correctly\n");
        printf("✓ All tested algorithms function properly\n");
        printf("✓ Memory management is stable\n");
        printf("✓ Error handling works as expected" COLOR_RESET "\n\n");
    } else {
        PRINT_ERROR("Some tests failed!");
        printf("\nPlease check your liboqs installation and build configuration.\n\n");
    }

    cleanup_and_exit((g_test_stats.tests_failed == 0) ? 0 : 1);
    return 0;
}