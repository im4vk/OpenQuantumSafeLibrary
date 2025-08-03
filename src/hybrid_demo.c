#include "demo_utils.h"

// Simulated classical cryptography functions (normally you'd use OpenSSL)
void simulate_classical_keygen(uint8_t *public_key, uint8_t *private_key, size_t key_len) {
    OQS_randombytes(public_key, key_len);
    OQS_randombytes(private_key, key_len);
}

void simulate_classical_sign(const uint8_t *message, size_t message_len, 
                           const uint8_t *private_key, size_t key_len,
                           uint8_t *signature, size_t *sig_len) {
    // Simulate classical signature (e.g., ECDSA)
    *sig_len = 64;  // Typical ECDSA signature size
    OQS_randombytes(signature, *sig_len);
    
    // Make signature depend on message and key (simplified)
    for (size_t i = 0; i < *sig_len && i < message_len; i++) {
        signature[i] ^= message[i];
    }
    for (size_t i = 0; i < *sig_len && i < key_len; i++) {
        signature[i] ^= private_key[i];
    }
}

int simulate_classical_verify(const uint8_t *message, size_t message_len,
                            const uint8_t *signature, size_t sig_len,
                            const uint8_t *public_key, size_t key_len) {
    // Simulate verification (in practice, this would be cryptographically sound)
    uint8_t test_sig[64];
    size_t test_len;
    simulate_classical_sign(message, message_len, public_key, key_len, test_sig, &test_len);
    return (sig_len == test_len && memcmp(signature, test_sig, sig_len) == 0);
}

void demonstrate_hybrid_signatures(void) {
    print_header("Hybrid Digital Signatures (Classical + Post-Quantum)");
    
    const char *pq_alg = "ML-DSA-65";
    const char *message = "Hybrid signature test message for quantum-resistant authentication";
    
    if (!is_sig_enabled(pq_alg)) {
        PRINT_WARNING("Post-quantum signature algorithm not available");
        return;
    }

    printf("Scenario: Creating signatures that are secure against both:\n");
    printf("  • Classical attacks (protected by ECDSA)\n");
    printf("  • Quantum attacks (protected by ML-DSA)\n\n");

    // Initialize post-quantum signature
    OQS_SIG *pq_sig = OQS_SIG_new(pq_alg);
    if (pq_sig == NULL) {
        PRINT_ERROR("Failed to initialize post-quantum signature");
        return;
    }

    // Allocate memory
    uint8_t *pq_public_key = safe_malloc(pq_sig->length_public_key);
    uint8_t *pq_secret_key = safe_malloc(pq_sig->length_secret_key);
    uint8_t *pq_signature = safe_malloc(pq_sig->length_signature);
    size_t pq_sig_len;

    // Classical key simulation (32 bytes for P-256)
    const size_t classical_key_len = 32;
    uint8_t classical_public_key[32];
    uint8_t classical_private_key[32];
    uint8_t classical_signature[64];
    size_t classical_sig_len;

    struct timespec start, end;

    PRINT_INFO("Phase 1: Key Generation");
    
    // Generate post-quantum keys
    clock_gettime(CLOCK_MONOTONIC, &start);
    if (OQS_SIG_keypair(pq_sig, pq_public_key, pq_secret_key) != OQS_SUCCESS) {
        PRINT_ERROR("Post-quantum key generation failed");
        goto cleanup;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double pq_keygen_time = get_time_diff(start, end);
    
    // Generate classical keys (simulated)
    clock_gettime(CLOCK_MONOTONIC, &start);
    simulate_classical_keygen(classical_public_key, classical_private_key, classical_key_len);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double classical_keygen_time = get_time_diff(start, end);

    PRINT_SUCCESS("Hybrid key generation completed");
    printf("  Post-quantum keys: %.3f ms\n", pq_keygen_time * 1000);
    printf("  Classical keys:    %.3f ms\n", classical_keygen_time * 1000);

    if (g_config.verbose) {
        print_hex(pq_public_key, pq_sig->length_public_key, "PQ Public Key");
        print_hex(classical_public_key, classical_key_len, "Classical Public Key");
    }

    PRINT_INFO("Phase 2: Hybrid Signing");
    
    // Sign with post-quantum algorithm
    clock_gettime(CLOCK_MONOTONIC, &start);
    if (OQS_SIG_sign(pq_sig, pq_signature, &pq_sig_len,
                     (const uint8_t *)message, strlen(message), pq_secret_key) != OQS_SUCCESS) {
        PRINT_ERROR("Post-quantum signing failed");
        goto cleanup;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double pq_sign_time = get_time_diff(start, end);

    // Sign with classical algorithm (simulated)
    clock_gettime(CLOCK_MONOTONIC, &start);
    simulate_classical_sign((const uint8_t *)message, strlen(message),
                          classical_private_key, classical_key_len,
                          classical_signature, &classical_sig_len);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double classical_sign_time = get_time_diff(start, end);

    PRINT_SUCCESS("Hybrid signing completed");
    printf("  Post-quantum signature: %zu bytes (%.3f ms)\n", pq_sig_len, pq_sign_time * 1000);
    printf("  Classical signature:    %zu bytes (%.3f ms)\n", classical_sig_len, classical_sign_time * 1000);
    printf("  Total signature size:   %zu bytes\n", pq_sig_len + classical_sig_len);

    if (g_config.verbose) {
        print_hex(pq_signature, pq_sig_len, "PQ Signature");
        print_hex(classical_signature, classical_sig_len, "Classical Signature");
    }

    PRINT_INFO("Phase 3: Hybrid Verification");
    
    // Verify post-quantum signature
    clock_gettime(CLOCK_MONOTONIC, &start);
    OQS_STATUS pq_result = OQS_SIG_verify(pq_sig, (const uint8_t *)message, strlen(message),
                                         pq_signature, pq_sig_len, pq_public_key);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double pq_verify_time = get_time_diff(start, end);

    // Verify classical signature (simulated)
    clock_gettime(CLOCK_MONOTONIC, &start);
    int classical_result = simulate_classical_verify((const uint8_t *)message, strlen(message),
                                                   classical_signature, classical_sig_len,
                                                   classical_public_key, classical_key_len);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double classical_verify_time = get_time_diff(start, end);

    // Both signatures must verify for the hybrid signature to be valid
    int hybrid_valid = (pq_result == OQS_SUCCESS) && classical_result;

    if (hybrid_valid) {
        PRINT_SUCCESS("Hybrid signature verification successful");
    } else {
        PRINT_ERROR("Hybrid signature verification failed");
        printf("  Post-quantum result: %s\n", (pq_result == OQS_SUCCESS) ? "VALID" : "INVALID");
        printf("  Classical result:    %s\n", classical_result ? "VALID" : "INVALID");
    }

    printf("  Post-quantum verify: %.3f ms\n", pq_verify_time * 1000);
    printf("  Classical verify:    %.3f ms\n", classical_verify_time * 1000);

    // Test with tampered message
    PRINT_INFO("Phase 4: Testing tampered message");
    const char *tampered_message = "Tampered message for hybrid signature testing";
    
    OQS_STATUS pq_tampered = OQS_SIG_verify(pq_sig, (const uint8_t *)tampered_message, strlen(tampered_message),
                                           pq_signature, pq_sig_len, pq_public_key);
    int classical_tampered = simulate_classical_verify((const uint8_t *)tampered_message, strlen(tampered_message),
                                                     classical_signature, classical_sig_len,
                                                     classical_public_key, classical_key_len);

    if (pq_tampered != OQS_SUCCESS && !classical_tampered) {
        PRINT_SUCCESS("Tampered message correctly rejected by both signatures");
    } else {
        PRINT_WARNING("Tampered message detection failed");
        printf("  PQ detection: %s\n", (pq_tampered != OQS_SUCCESS) ? "DETECTED" : "MISSED");
        printf("  Classical detection: %s\n", !classical_tampered ? "DETECTED" : "MISSED");
    }

cleanup:
    safe_free(pq_public_key);
    safe_free(pq_secret_key);
    safe_free(pq_signature);
    OQS_SIG_free(pq_sig);

    printf("\n" COLOR_GREEN "Hybrid Signature Benefits:\n");
    printf("• Dual protection: Secure against both classical and quantum attacks\n");
    printf("• Crypto agility: Can phase out classical component when quantum computers arrive\n");
    printf("• Compliance: Meets both current and future security requirements\n");
    printf("• Risk mitigation: No single point of cryptographic failure" COLOR_RESET "\n");
}

void demonstrate_migration_strategy(void) {
    print_separator();
    printf(COLOR_MAGENTA "Migration Strategy Demonstration\n" COLOR_RESET);
    
    printf("Demonstrating gradual migration from classical to post-quantum crypto:\n\n");

    const char *strategies[] = {
        "1. Classical Only (Current State)",
        "2. Hybrid Approach (Transition Phase)", 
        "3. Post-Quantum Only (Future State)"
    };

    for (int i = 0; i < 3; i++) {
        printf(COLOR_YELLOW "%s\n" COLOR_RESET, strategies[i]);
        
        switch (i) {
            case 0:
                printf("  • Uses ECDSA P-256 for signatures\n");
                printf("  • Fast performance, small signatures\n");
                printf("  • Vulnerable to quantum attacks\n");
                printf("  • Current industry standard\n");
                break;
                
            case 1:
                printf("  • Uses ECDSA + ML-DSA together\n");
                printf("  • Larger signatures, moderate performance\n");
                printf("  • Secure against both classical and quantum attacks\n");
                printf("  • Recommended transition approach\n");
                break;
                
            case 2:
                printf("  • Uses ML-DSA only\n");
                printf("  • Optimized for post-quantum world\n");
                printf("  • Quantum-resistant by design\n");
                printf("  • Future-proof solution\n");
                break;
        }
        printf("\n");
    }

    printf(COLOR_BLUE "Migration Timeline Recommendations:\n" COLOR_RESET);
    printf("Phase 1 (Now - 2030):     Implement hybrid solutions\n");
    printf("Phase 2 (2030 - 2035):    Gradual classical deprecation\n");
    printf("Phase 3 (2035+):          Pure post-quantum deployment\n\n");

    printf(COLOR_GREEN "Implementation Strategy:\n" COLOR_RESET);
    printf("1. Start with hybrid implementations in non-critical systems\n");
    printf("2. Develop crypto agility frameworks\n");
    printf("3. Train teams on post-quantum algorithms\n");
    printf("4. Update compliance and security policies\n");
    printf("5. Plan for algorithm lifecycle management\n");
}

int main(int argc, char *argv[]) {
    // Parse command line arguments  
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--verbose") == 0 || strcmp(argv[i], "-v") == 0) {
            g_config.verbose = 1;
        } else if (strcmp(argv[i], "--show-keys") == 0) {
            g_config.show_keys = 1;
        } else if (strcmp(argv[i], "--quiet") == 0 || strcmp(argv[i], "-q") == 0) {
            g_config.verbose = 0;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: %s [options]\n", argv[0]);
            printf("Options:\n");
            printf("  -v, --verbose    Show detailed output\n");
            printf("  -q, --quiet      Minimal output\n");
            printf("  --show-keys      Display full keys (security risk!)\n");
            printf("  -h, --help       Show this help\n");
            return 0;
        }
    }

    // Initialize liboqs
    OQS_init();
    
    printf("This demo showcases hybrid cryptography: combining classical and post-quantum algorithms.\n");
    printf("Hybrid approaches provide a secure migration path to quantum-resistant cryptography.\n\n");

    // Run demonstrations
    demonstrate_hybrid_signatures();
    demonstrate_migration_strategy();

    print_separator();
    PRINT_SUCCESS("Hybrid cryptography demonstration completed!");
    printf("\n" COLOR_CYAN "Key insights:\n");
    printf("• Hybrid crypto provides the best of both worlds during transition\n");
    printf("• Migration should be gradual and well-planned\n");
    printf("• Crypto agility is essential for long-term security\n");
    printf("• Organizations should start hybrid implementations now" COLOR_RESET "\n\n");

    cleanup_and_exit(0);
    return 0;
}