#include "demo_utils.h"

// List of signature algorithms to demonstrate
static const char *sig_algorithms[] = {
    "ML-DSA-44",       // NIST standard (Dilithium2)
    "ML-DSA-65",       // NIST standard (Dilithium3)
    "ML-DSA-87",       // NIST standard (Dilithium5)
    "SLH-DSA-SHAKE-128f",  // NIST standard (SPHINCS+)
    "SLH-DSA-SHAKE-192f",  // NIST standard (SPHINCS+)
    "SLH-DSA-SHAKE-256f",  // NIST standard (SPHINCS+)
    "Falcon-512",      // Compact signatures
    "Falcon-1024",     // Compact signatures (higher security)
    NULL
};

void demonstrate_sig_algorithm(const char *alg_name) {
    print_separator();
    print_algorithm_info(alg_name, "Signature");
    
    if (!is_sig_enabled(alg_name)) {
        PRINT_WARNING("Algorithm not enabled in this build");
        return;
    }

    OQS_SIG *sig = OQS_SIG_new(alg_name);
    if (sig == NULL) {
        PRINT_ERROR("Failed to initialize signature algorithm");
        return;
    }

    // Test messages of different sizes
    const char *messages[] = {
        "Hello, quantum-resistant world!",
        "This is a longer message to test the signature scheme with more substantial content. "
        "Post-quantum cryptography ensures our digital signatures remain secure even against "
        "powerful quantum computers that can break RSA and ECDSA.",
        "Short msg",
        ""  // Empty message
    };
    const int num_messages = sizeof(messages) / sizeof(messages[0]);

    // Allocate memory for cryptographic operations
    uint8_t *public_key = safe_malloc(sig->length_public_key);
    uint8_t *secret_key = safe_malloc(sig->length_secret_key);
    uint8_t *signature = safe_malloc(sig->length_signature);
    size_t signature_len;

    struct timespec start, end;
    perf_stats_t stats = {0};

    PRINT_INFO("Step 1: Key Generation");
    clock_gettime(CLOCK_MONOTONIC, &start);
    OQS_STATUS rc = OQS_SIG_keypair(sig, public_key, secret_key);
    clock_gettime(CLOCK_MONOTONIC, &end);
    stats.keygen_time = get_time_diff(start, end);

    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Key generation failed");
        goto cleanup;
    }
    PRINT_SUCCESS("Key generation completed");
    
    if (g_config.verbose) {
        print_hex(public_key, sig->length_public_key, "Public Key");
        if (g_config.show_keys) {
            print_hex(secret_key, sig->length_secret_key, "Secret Key");
        }
    }

    // Test with multiple messages
    double total_sign_time = 0;
    double total_verify_time = 0;
    int successful_tests = 0;

    for (int i = 0; i < num_messages; i++) {
        const char *message = messages[i];
        size_t message_len = strlen(message);
        
        printf("\n" COLOR_YELLOW "Testing message %d: ", i + 1);
        if (message_len == 0) {
            printf("(empty message)" COLOR_RESET "\n");
        } else if (message_len > 50) {
            printf("\"%.47s...\"" COLOR_RESET "\n", message);
        } else {
            printf("\"%s\"" COLOR_RESET "\n", message);
        }

        // Sign message
        PRINT_INFO("Step 2: Signing message");
        clock_gettime(CLOCK_MONOTONIC, &start);
        rc = OQS_SIG_sign(sig, signature, &signature_len, 
                         (const uint8_t *)message, message_len, secret_key);
        clock_gettime(CLOCK_MONOTONIC, &end);
        double sign_time = get_time_diff(start, end);
        total_sign_time += sign_time;

        if (rc != OQS_SUCCESS) {
            PRINT_ERROR("Signing failed");
            continue;
        }
        PRINT_SUCCESS("Message signed successfully");
        
        if (g_config.verbose && i == 0) {  // Show signature details for first message only
            print_hex(signature, signature_len, "Signature");
            printf("Signature length: %zu bytes (max: %zu)\n", signature_len, sig->length_signature);
        }

        // Verify signature
        PRINT_INFO("Step 3: Verifying signature");
        clock_gettime(CLOCK_MONOTONIC, &start);
        rc = OQS_SIG_verify(sig, (const uint8_t *)message, message_len, 
                           signature, signature_len, public_key);
        clock_gettime(CLOCK_MONOTONIC, &end);
        double verify_time = get_time_diff(start, end);
        total_verify_time += verify_time;

        if (rc == OQS_SUCCESS) {
            PRINT_SUCCESS("Signature verification successful");
            successful_tests++;
        } else {
            PRINT_ERROR("Signature verification failed");
        }

        // Test with modified message (should fail)
        if (message_len > 0) {
            PRINT_INFO("Step 4: Testing tampered message");
            char *tampered_message = safe_malloc(message_len + 1);
            strcpy(tampered_message, message);
            tampered_message[0] = (tampered_message[0] == 'H') ? 'h' : 'H';  // Change first character
            
            rc = OQS_SIG_verify(sig, (const uint8_t *)tampered_message, message_len, 
                               signature, signature_len, public_key);
            
            if (rc != OQS_SUCCESS) {
                PRINT_SUCCESS("Tampered message correctly rejected");
            } else {
                PRINT_ERROR("Tampered message incorrectly accepted!");
            }
            safe_free(tampered_message);
        }
    }

    // Calculate average times
    stats.operation_time = total_sign_time / num_messages;
    stats.verify_time = total_verify_time / num_messages;

    // Performance summary
    printf("\n" COLOR_YELLOW "Performance Results (average over %d messages):" COLOR_RESET "\n", num_messages);
    printf("  Key Generation: %.3f ms\n", stats.keygen_time * 1000);
    printf("  Signing:        %.3f ms\n", stats.operation_time * 1000);
    printf("  Verification:   %.3f ms\n", stats.verify_time * 1000);
    printf("  Success Rate:   %d/%d tests\n", successful_tests, num_messages);

cleanup:
    safe_free(public_key);
    safe_free(secret_key);
    safe_free(signature);
    OQS_SIG_free(sig);
}

void demonstrate_multi_signature(void) {
    print_separator();
    printf(COLOR_MAGENTA "Multi-Signature Demonstration\n" COLOR_RESET);
    
    const char *alg = "ML-DSA-65";  // Use Dilithium3 for this demo
    if (!is_sig_enabled(alg)) {
        PRINT_WARNING("ML-DSA-65 not available for multi-signature demo");
        return;
    }

    const char *document = "Important contract requiring multiple signatures";
    const char *signers[] = {"Alice", "Bob", "Charlie"};
    const int num_signers = sizeof(signers) / sizeof(signers[0]);

    PRINT_INFO("Scenario: Multi-party document signing");
    printf("Document: \"%s\"\n", document);
    printf("Signers: ");
    for (int i = 0; i < num_signers; i++) {
        printf("%s%s", signers[i], (i < num_signers - 1) ? ", " : "\n");
    }
    printf("\n");

    // Create signature instances for each signer
    OQS_SIG *sig_schemes[num_signers];
    uint8_t *public_keys[num_signers];
    uint8_t *secret_keys[num_signers];
    uint8_t *signatures[num_signers];
    size_t signature_lens[num_signers];

    // Initialize all signers
    for (int i = 0; i < num_signers; i++) {
        sig_schemes[i] = OQS_SIG_new(alg);
        if (sig_schemes[i] == NULL) {
            PRINT_ERROR("Failed to initialize signature scheme");
            return;
        }
        
        public_keys[i] = safe_malloc(sig_schemes[i]->length_public_key);
        secret_keys[i] = safe_malloc(sig_schemes[i]->length_secret_key);
        signatures[i] = safe_malloc(sig_schemes[i]->length_signature);

        // Generate keypair for each signer
        if (OQS_SIG_keypair(sig_schemes[i], public_keys[i], secret_keys[i]) != OQS_SUCCESS) {
            PRINT_ERROR("Keypair generation failed");
            return;
        }
        printf("✓ %s: Keypair generated\n", signers[i]);
    }

    // Each signer signs the document
    printf("\n" COLOR_BLUE "Signing phase:\n" COLOR_RESET);
    for (int i = 0; i < num_signers; i++) {
        if (OQS_SIG_sign(sig_schemes[i], signatures[i], &signature_lens[i],
                         (const uint8_t *)document, strlen(document), 
                         secret_keys[i]) != OQS_SUCCESS) {
            PRINT_ERROR("Signing failed");
            return;
        }
        printf("✓ %s: Document signed (%zu bytes)\n", signers[i], signature_lens[i]);
    }

    // Verification phase
    printf("\n" COLOR_BLUE "Verification phase:\n" COLOR_RESET);
    int valid_signatures = 0;
    for (int i = 0; i < num_signers; i++) {
        if (OQS_SIG_verify(sig_schemes[i], (const uint8_t *)document, strlen(document),
                          signatures[i], signature_lens[i], public_keys[i]) == OQS_SUCCESS) {
            printf("✓ %s: Signature valid\n", signers[i]);
            valid_signatures++;
        } else {
            printf("✗ %s: Signature invalid\n", signers[i]);
        }
    }

    if (valid_signatures == num_signers) {
        PRINT_SUCCESS("All signatures verified! Document is authentic");
    } else {
        PRINT_ERROR("Some signatures failed verification");
    }

    // Cleanup
    for (int i = 0; i < num_signers; i++) {
        safe_free(public_keys[i]);
        safe_free(secret_keys[i]);
        safe_free(signatures[i]);
        OQS_SIG_free(sig_schemes[i]);
    }

    printf("\n" COLOR_GREEN "Multi-signature benefits:\n");
    printf("• Non-repudiation: Each signer's identity is cryptographically proven\n");
    printf("• Independence: Each signature is generated independently\n");
    printf("• Quantum resistance: All signatures remain secure against quantum attacks" COLOR_RESET "\n");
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

    print_header("liboqs Digital Signature Demo");
    
    printf("This demo showcases quantum-resistant digital signatures using liboqs.\n");
    printf("Digital signatures provide authentication, integrity, and non-repudiation.\n\n");

    // Initialize liboqs
    OQS_init();
    
    printf(COLOR_BLUE "Available signature algorithms in this demo:\n" COLOR_RESET);
    for (int i = 0; sig_algorithms[i] != NULL; i++) {
        const char *status = is_sig_enabled(sig_algorithms[i]) ? "✓" : "✗";
        printf("  %s %s\n", status, sig_algorithms[i]);
    }
    printf("\n");

    // Demonstrate each algorithm
    for (int i = 0; sig_algorithms[i] != NULL; i++) {
        demonstrate_sig_algorithm(sig_algorithms[i]);
    }

    // Show multi-signature scenario
    demonstrate_multi_signature();

    print_separator();
    PRINT_SUCCESS("Digital signature demonstration completed successfully!");
    printf("\n" COLOR_CYAN "Key takeaways:\n");
    printf("• Post-quantum signatures resist both classical and quantum attacks\n");
    printf("• Different algorithms offer various signature size/speed tradeoffs\n");
    printf("• Message tampering is immediately detectable\n");
    printf("• Multi-party scenarios work seamlessly with quantum-resistant crypto" COLOR_RESET "\n\n");

    cleanup_and_exit(0);
    return 0;
}