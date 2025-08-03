#include "demo_utils.h"

typedef struct {
    const char *name;
    const char *type;
    double keygen_time;
    double operation_time;  // encaps/sign
    double verify_time;     // decaps/verify
    size_t public_key_size;
    size_t secret_key_size;
    size_t operation_size;  // ciphertext/signature
} benchmark_result_t;

void benchmark_kem_algorithm(const char *alg_name, benchmark_result_t *result) {
    if (!is_kem_enabled(alg_name)) {
        result->name = alg_name;
        result->type = "KEM (disabled)";
        return;
    }

    OQS_KEM *kem = OQS_KEM_new(alg_name);
    if (kem == NULL) {
        result->name = alg_name;
        result->type = "KEM (failed)";
        return;
    }

    // Store algorithm info
    result->name = alg_name;
    result->type = "KEM";
    result->public_key_size = kem->length_public_key;
    result->secret_key_size = kem->length_secret_key;
    result->operation_size = kem->length_ciphertext;

    // Allocate memory
    uint8_t *public_key = safe_malloc(kem->length_public_key);
    uint8_t *secret_key = safe_malloc(kem->length_secret_key);
    uint8_t *ciphertext = safe_malloc(kem->length_ciphertext);
    uint8_t *shared_secret_e = safe_malloc(kem->length_shared_secret);
    uint8_t *shared_secret_d = safe_malloc(kem->length_shared_secret);

    struct timespec start, end;
    
    // Benchmark key generation
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < g_config.benchmark_iterations; i++) {
        OQS_KEM_keypair(kem, public_key, secret_key);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    result->keygen_time = get_time_diff(start, end) / g_config.benchmark_iterations;

    // Generate one keypair for encaps/decaps benchmarks
    OQS_KEM_keypair(kem, public_key, secret_key);

    // Benchmark encapsulation
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < g_config.benchmark_iterations; i++) {
        OQS_KEM_encaps(kem, ciphertext, shared_secret_e, public_key);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    result->operation_time = get_time_diff(start, end) / g_config.benchmark_iterations;

    // Benchmark decapsulation
    OQS_KEM_encaps(kem, ciphertext, shared_secret_e, public_key);  // Get a valid ciphertext
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < g_config.benchmark_iterations; i++) {
        OQS_KEM_decaps(kem, shared_secret_d, ciphertext, secret_key);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    result->verify_time = get_time_diff(start, end) / g_config.benchmark_iterations;

    // Cleanup
    safe_free(public_key);
    safe_free(secret_key);
    safe_free(ciphertext);
    safe_free(shared_secret_e);
    safe_free(shared_secret_d);
    OQS_KEM_free(kem);
}

void benchmark_sig_algorithm(const char *alg_name, benchmark_result_t *result) {
    if (!is_sig_enabled(alg_name)) {
        result->name = alg_name;
        result->type = "Signature (disabled)";
        return;
    }

    OQS_SIG *sig = OQS_SIG_new(alg_name);
    if (sig == NULL) {
        result->name = alg_name;
        result->type = "Signature (failed)";
        return;
    }

    // Store algorithm info
    result->name = alg_name;
    result->type = "Signature";
    result->public_key_size = sig->length_public_key;
    result->secret_key_size = sig->length_secret_key;
    result->operation_size = sig->length_signature;

    // Test message
    const char *message = "Benchmark test message for performance evaluation";
    size_t message_len = strlen(message);

    // Allocate memory
    uint8_t *public_key = safe_malloc(sig->length_public_key);
    uint8_t *secret_key = safe_malloc(sig->length_secret_key);
    uint8_t *signature = safe_malloc(sig->length_signature);
    size_t signature_len;

    struct timespec start, end;
    
    // Benchmark key generation
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < g_config.benchmark_iterations; i++) {
        OQS_SIG_keypair(sig, public_key, secret_key);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    result->keygen_time = get_time_diff(start, end) / g_config.benchmark_iterations;

    // Generate one keypair for sign/verify benchmarks
    OQS_SIG_keypair(sig, public_key, secret_key);

    // Benchmark signing
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < g_config.benchmark_iterations; i++) {
        OQS_SIG_sign(sig, signature, &signature_len,
                     (const uint8_t *)message, message_len, secret_key);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    result->operation_time = get_time_diff(start, end) / g_config.benchmark_iterations;

    // Benchmark verification
    OQS_SIG_sign(sig, signature, &signature_len,
                 (const uint8_t *)message, message_len, secret_key);  // Get a valid signature
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < g_config.benchmark_iterations; i++) {
        OQS_SIG_verify(sig, (const uint8_t *)message, message_len,
                      signature, signature_len, public_key);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    result->verify_time = get_time_diff(start, end) / g_config.benchmark_iterations;

    // Cleanup
    safe_free(public_key);
    safe_free(secret_key);
    safe_free(signature);
    OQS_SIG_free(sig);
}

void print_benchmark_table(benchmark_result_t *results, int count, const char *category) {
    printf("\n" COLOR_BLUE "═══ %s Performance Results ═══\n" COLOR_RESET, category);
    printf("%-20s | %8s | %8s | %8s | %8s | %8s | %8s\n",
           "Algorithm", "KeyGen", "Operation", "Verify", "PubKey", "SecKey", "OpSize");
    printf("%-20s-+-%-8s-+-%-8s-+-%-8s-+-%-8s-+-%-8s-+-%-8s\n",
           "--------------------", "--------", "--------", "--------", 
           "--------", "--------", "--------");

    for (int i = 0; i < count; i++) {
        if (strstr(results[i].type, "disabled") || strstr(results[i].type, "failed")) {
            printf("%-20s | %-43s\n", results[i].name, results[i].type);
            continue;
        }

        printf("%-20s | %7.2f | %7.2f | %7.2f | %7zu | %7zu | %7zu\n",
               results[i].name,
               results[i].keygen_time * 1000,      // ms
               results[i].operation_time * 1000,   // ms
               results[i].verify_time * 1000,      // ms
               results[i].public_key_size,         // bytes
               results[i].secret_key_size,         // bytes
               results[i].operation_size);         // bytes
    }
    printf("\nTimes in milliseconds, sizes in bytes (%d iterations)\n", g_config.benchmark_iterations);
}

void performance_comparison(void) {
    printf("\n" COLOR_YELLOW "Performance Comparison with Classical Algorithms:\n" COLOR_RESET);
    printf("┌─────────────────────┬──────────────────┬─────────────────┬────────────────┐\n");
    printf("│ Algorithm Type      │ Key Generation   │ Operation Time  │ Key/Sig Size   │\n");
    printf("├─────────────────────┼──────────────────┼─────────────────┼────────────────┤\n");
    printf("│ RSA-2048 (classical)│      ~10 ms      │     ~1 ms       │   256/256 B    │\n");
    printf("│ ECDSA P-256 (class) │      ~0.5 ms     │     ~0.5 ms     │    64/64 B     │\n");
    printf("│ ML-DSA-65 (PQ)      │      ~1-2 ms     │     ~2-3 ms     │  1952/4032 B   │\n");
    printf("│ ML-KEM-768 (PQ)     │      ~0.1 ms     │     ~0.1 ms     │  1184/2400 B   │\n");
    printf("│ SLH-DSA (PQ)        │      ~0.01 ms    │    ~50-100 ms   │    32/17kb B   │\n");
    printf("└─────────────────────┴──────────────────┴─────────────────┴────────────────┘\n");
    printf("\nKey observations:\n");
    printf("• KEM algorithms are generally fast (competitive with classical)\n");
    printf("• Signature algorithms vary widely in performance\n");
    printf("• Post-quantum keys/signatures are larger than classical\n");
    printf("• Hash-based signatures (SLH-DSA) are slow but very secure\n");
}

void security_level_analysis(void) {
    printf("\n" COLOR_YELLOW "NIST Security Level Analysis:\n" COLOR_RESET);
    printf("┌─────────────┬─────────────────┬─────────────────┬─────────────────────────┐\n");
    printf("│ NIST Level  │ Classical Bits  │ Quantum Bits    │ Equivalent Classical    │\n");
    printf("├─────────────┼─────────────────┼─────────────────┼─────────────────────────┤\n");
    printf("│ Level 1     │      128        │       64        │ AES-128, SHA-256        │\n");
    printf("│ Level 3     │      192        │       96        │ AES-192, SHA-384        │\n");
    printf("│ Level 5     │      256        │      128        │ AES-256, SHA-512        │\n");
    printf("└─────────────┴─────────────────┴─────────────────┴─────────────────────────┘\n");
    printf("\nAlgorithm Security Levels:\n");
    printf("• ML-KEM-512 / ML-DSA-44:  Level 1 (128-bit classical, 64-bit quantum)\n");
    printf("• ML-KEM-768 / ML-DSA-65:  Level 3 (192-bit classical, 96-bit quantum)\n");
    printf("• ML-KEM-1024 / ML-DSA-87: Level 5 (256-bit classical, 128-bit quantum)\n");
    printf("• Most organizations should target Level 3 or higher\n");
}

int main(int argc, char *argv[]) {
    // Default benchmark settings
    g_config.benchmark_iterations = 100;
    g_config.verbose = 0;

    // Parse command line arguments
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--iterations") == 0 || strcmp(argv[i], "-i") == 0) {
            if (i + 1 < argc) {
                g_config.benchmark_iterations = atoi(argv[++i]);
                if (g_config.benchmark_iterations <= 0) {
                    g_config.benchmark_iterations = 100;
                }
            }
        } else if (strcmp(argv[i], "--verbose") == 0 || strcmp(argv[i], "-v") == 0) {
            g_config.verbose = 1;
        } else if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            printf("Usage: %s [options]\n", argv[0]);
            printf("Options:\n");
            printf("  -i, --iterations N   Number of benchmark iterations (default: 100)\n");
            printf("  -v, --verbose        Show detailed progress\n");
            printf("  -h, --help           Show this help\n");
            return 0;
        }
    }

    print_header("liboqs Performance Benchmark Suite");
    
    printf("Benchmarking post-quantum cryptographic algorithms from liboqs.\n");
    printf("This provides performance and size comparisons across different algorithms.\n");
    printf("Iterations per test: %d\n\n", g_config.benchmark_iterations);

    // Initialize liboqs
    OQS_init();

    // KEM algorithms to benchmark
    const char *kem_algs[] = {
        "ML-KEM-512", "ML-KEM-768", "ML-KEM-1024",
        "Classic-McEliece-348864", "Classic-McEliece-460896",
        "BIKE-L1", "BIKE-L3",
        NULL
    };

    // Signature algorithms to benchmark
    const char *sig_algs[] = {
        "ML-DSA-44", "ML-DSA-65", "ML-DSA-87",
        "SLH-DSA-SHAKE-128f", "SLH-DSA-SHAKE-192f", "SLH-DSA-SHAKE-256f",
        "Falcon-512", "Falcon-1024",
        NULL
    };

    // Count algorithms
    int kem_count = 0, sig_count = 0;
    while (kem_algs[kem_count]) kem_count++;
    while (sig_algs[sig_count]) sig_count++;

    // Allocate results arrays
    benchmark_result_t *kem_results = safe_malloc(kem_count * sizeof(benchmark_result_t));
    benchmark_result_t *sig_results = safe_malloc(sig_count * sizeof(benchmark_result_t));

    // Benchmark KEM algorithms
    printf(COLOR_BLUE "Benchmarking KEM algorithms...\n" COLOR_RESET);
    for (int i = 0; i < kem_count; i++) {
        if (g_config.verbose) {
            printf("  Testing %s...\n", kem_algs[i]);
        }
        benchmark_kem_algorithm(kem_algs[i], &kem_results[i]);
    }

    // Benchmark signature algorithms
    printf(COLOR_BLUE "Benchmarking signature algorithms...\n" COLOR_RESET);
    for (int i = 0; i < sig_count; i++) {
        if (g_config.verbose) {
            printf("  Testing %s...\n", sig_algs[i]);
        }
        benchmark_sig_algorithm(sig_algs[i], &sig_results[i]);
    }

    // Print results
    print_benchmark_table(kem_results, kem_count, "KEM");
    print_benchmark_table(sig_results, sig_count, "Digital Signature");

    // Additional analysis
    performance_comparison();
    security_level_analysis();

    print_separator();
    PRINT_SUCCESS("Benchmark suite completed successfully!");
    printf("\n" COLOR_CYAN "Benchmark insights:\n");
    printf("• Performance varies significantly between algorithm families\n");
    printf("• Lattice-based algorithms generally offer good performance\n");
    printf("• Hash-based signatures prioritize security over speed\n");
    printf("• Choose algorithms based on your security/performance requirements" COLOR_RESET "\n\n");

    // Cleanup
    safe_free(kem_results);
    safe_free(sig_results);
    
    cleanup_and_exit(0);
    return 0;
}