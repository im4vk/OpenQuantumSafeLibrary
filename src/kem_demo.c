#include "demo_utils.h"

// List of KEM algorithms to demonstrate
static const char *kem_algorithms[] = {
    "ML-KEM-512",      // NIST standard (Kyber-512)
    "ML-KEM-768",      // NIST standard (Kyber-768) 
    "ML-KEM-1024",     // NIST standard (Kyber-1024)
    "Classic-McEliece-348864",  // Code-based
    "Classic-McEliece-460896",  // Code-based (higher security)
    "BIKE-L1",         // Code-based alternative
    "BIKE-L3",         // Code-based alternative (higher security)
    NULL
};

void demonstrate_kem_algorithm(const char *alg_name) {
    print_separator();
    print_algorithm_info(alg_name, "KEM");
    
    if (!is_kem_enabled(alg_name)) {
        PRINT_WARNING("Algorithm not enabled in this build");
        return;
    }

    OQS_KEM *kem = OQS_KEM_new(alg_name);
    if (kem == NULL) {
        PRINT_ERROR("Failed to initialize KEM algorithm");
        return;
    }

    // Allocate memory for cryptographic operations
    uint8_t *public_key = safe_malloc(kem->length_public_key);
    uint8_t *secret_key = safe_malloc(kem->length_secret_key);
    uint8_t *ciphertext = safe_malloc(kem->length_ciphertext);
    uint8_t *shared_secret_alice = safe_malloc(kem->length_shared_secret);
    uint8_t *shared_secret_bob = safe_malloc(kem->length_shared_secret);

    struct timespec start, end;
    perf_stats_t stats = {0};

    PRINT_INFO("Step 1: Key Generation (Bob generates keypair)");
    clock_gettime(CLOCK_MONOTONIC, &start);
    OQS_STATUS rc = OQS_KEM_keypair(kem, public_key, secret_key);
    clock_gettime(CLOCK_MONOTONIC, &end);
    stats.keygen_time = get_time_diff(start, end);

    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Key generation failed");
        goto cleanup;
    }
    PRINT_SUCCESS("Key generation completed");
    
    if (g_config.verbose) {
        print_hex(public_key, kem->length_public_key, "Public Key");
        if (g_config.show_keys) {
            print_hex(secret_key, kem->length_secret_key, "Secret Key");
        }
    }

    PRINT_INFO("Step 2: Encapsulation (Alice generates shared secret)");
    clock_gettime(CLOCK_MONOTONIC, &start);
    rc = OQS_KEM_encaps(kem, ciphertext, shared_secret_alice, public_key);
    clock_gettime(CLOCK_MONOTONIC, &end);
    stats.operation_time = get_time_diff(start, end);

    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Encapsulation failed");
        goto cleanup;
    }
    PRINT_SUCCESS("Encapsulation completed");
    
    if (g_config.verbose) {
        print_hex(ciphertext, kem->length_ciphertext, "Ciphertext");
        print_hex(shared_secret_alice, kem->length_shared_secret, "Alice's Shared Secret");
    }

    PRINT_INFO("Step 3: Decapsulation (Bob recovers shared secret)");
    clock_gettime(CLOCK_MONOTONIC, &start);
    rc = OQS_KEM_decaps(kem, shared_secret_bob, ciphertext, secret_key);
    clock_gettime(CLOCK_MONOTONIC, &end);
    stats.verify_time = get_time_diff(start, end);

    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Decapsulation failed");
        goto cleanup;
    }
    PRINT_SUCCESS("Decapsulation completed");
    
    if (g_config.verbose) {
        print_hex(shared_secret_bob, kem->length_shared_secret, "Bob's Shared Secret");
    }

    // Verify shared secrets match
    if (compare_arrays(shared_secret_alice, shared_secret_bob, kem->length_shared_secret)) {
        PRINT_SUCCESS("Shared secrets match! Key exchange successful");
    } else {
        PRINT_ERROR("Shared secrets don't match! Key exchange failed");
        goto cleanup;
    }

    // Performance summary
    printf("\n" COLOR_YELLOW "Performance Results:" COLOR_RESET "\n");
    printf("  Key Generation: %.3f ms\n", stats.keygen_time * 1000);
    printf("  Encapsulation:  %.3f ms\n", stats.operation_time * 1000);
    printf("  Decapsulation:  %.3f ms\n", stats.verify_time * 1000);
    printf("  Total Time:     %.3f ms\n", (stats.keygen_time + stats.operation_time + stats.verify_time) * 1000);

cleanup:
    safe_free(public_key);
    safe_free(secret_key);
    safe_free(ciphertext);
    safe_free(shared_secret_alice);
    safe_free(shared_secret_bob);
    OQS_KEM_free(kem);
}

void demonstrate_hybrid_kem(void) {
    print_separator();
    printf(COLOR_MAGENTA "Hybrid KEM Demonstration (Classical + Post-Quantum)\n" COLOR_RESET);
    
    const char *pq_alg = "ML-KEM-768";
    if (!is_kem_enabled(pq_alg)) {
        PRINT_WARNING("Post-quantum algorithm not available for hybrid demo");
        return;
    }

    PRINT_INFO("Demonstrating hybrid approach:");
    printf("  1. Use ML-KEM-768 for quantum resistance\n");
    printf("  2. Combine with classical ECDH (conceptually)\n");
    printf("  3. XOR both shared secrets for hybrid security\n\n");

    // For this demo, we'll just show the PQ part
    // In practice, you'd also do ECDH and combine the results
    OQS_KEM *kem = OQS_KEM_new(pq_alg);
    if (kem == NULL) {
        PRINT_ERROR("Failed to initialize hybrid KEM");
        return;
    }

    uint8_t *public_key = safe_malloc(kem->length_public_key);
    uint8_t *secret_key = safe_malloc(kem->length_secret_key);
    uint8_t *ciphertext = safe_malloc(kem->length_ciphertext);
    uint8_t *pq_shared_secret = safe_malloc(kem->length_shared_secret);

    // Post-quantum component
    PRINT_INFO("Post-quantum component (ML-KEM):");
    if (OQS_KEM_keypair(kem, public_key, secret_key) != OQS_SUCCESS ||
        OQS_KEM_encaps(kem, ciphertext, pq_shared_secret, public_key) != OQS_SUCCESS) {
        PRINT_ERROR("Hybrid KEM failed");
        goto cleanup_hybrid;
    }
    
    PRINT_SUCCESS("Post-quantum key exchange completed");
    if (g_config.verbose) {
        print_hex(pq_shared_secret, kem->length_shared_secret, "PQ Shared Secret");
    }

    // Simulate classical component (normally you'd do real ECDH here)
    uint8_t classical_secret[32];
    OQS_randombytes(classical_secret, sizeof(classical_secret));
    
    PRINT_INFO("Classical component (simulated ECDH):");
    PRINT_SUCCESS("Classical key exchange completed");
    if (g_config.verbose) {
        print_hex(classical_secret, sizeof(classical_secret), "Classical Secret");
    }

    // Combine secrets (simplified - normally use proper KDF)
    uint8_t hybrid_secret[32];
    for (int i = 0; i < 32; i++) {
        hybrid_secret[i] = pq_shared_secret[i] ^ classical_secret[i];
    }

    PRINT_SUCCESS("Hybrid shared secret computed");
    if (g_config.verbose) {
        print_hex(hybrid_secret, sizeof(hybrid_secret), "Hybrid Secret");
    }

    printf("\n" COLOR_GREEN "✓ Hybrid approach provides both:\n");
    printf("  - Quantum resistance (from ML-KEM)\n");
    printf("  - Classical security (from ECDH)\n");
    printf("  - Forward secrecy and crypto agility" COLOR_RESET "\n");

cleanup_hybrid:
    safe_free(public_key);
    safe_free(secret_key);
    safe_free(ciphertext);
    safe_free(pq_shared_secret);
    OQS_KEM_free(kem);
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

    print_header("liboqs Key Encapsulation Mechanism (KEM) Demo");
    
    printf("This demo showcases quantum-resistant key exchange using liboqs.\n");
    printf("KEMs provide secure key establishment that resists quantum attacks.\n\n");

    // Initialize liboqs
    OQS_init();
    
    printf(COLOR_BLUE "Available KEM algorithms in this demo:\n" COLOR_RESET);
    for (int i = 0; kem_algorithms[i] != NULL; i++) {
        const char *status = is_kem_enabled(kem_algorithms[i]) ? "✓" : "✗";
        printf("  %s %s\n", status, kem_algorithms[i]);
    }
    printf("\n");

    // Demonstrate each algorithm
    for (int i = 0; kem_algorithms[i] != NULL; i++) {
        demonstrate_kem_algorithm(kem_algorithms[i]);
    }

    // Show hybrid approach
    demonstrate_hybrid_kem();

    print_separator();
    PRINT_SUCCESS("KEM demonstration completed successfully!");
    printf("\n" COLOR_CYAN "Key takeaways:\n");
    printf("• KEMs provide quantum-resistant key exchange\n");
    printf("• Different algorithms offer various security/performance tradeoffs\n");
    printf("• Hybrid approaches combine quantum and classical security\n");
    printf("• liboqs makes post-quantum crypto accessible and practical" COLOR_RESET "\n\n");

    cleanup_and_exit(0);
    return 0;
}