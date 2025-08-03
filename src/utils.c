#include "demo_utils.h"

// Global configuration
demo_config_t g_config = {
    .verbose = 1,
    .benchmark_iterations = 1000,
    .show_keys = 0
};

void print_header(const char *title) {
    printf("\n" COLOR_CYAN "╔══════════════════════════════════════════════════════════════╗\n");
    printf("║ %-60s ║\n", title);
    printf("╚══════════════════════════════════════════════════════════════╝" COLOR_RESET "\n\n");
}

void print_separator(void) {
    printf(COLOR_CYAN "─────────────────────────────────────────────────────────────\n" COLOR_RESET);
}

void print_hex(const uint8_t *data, size_t len, const char *label) {
    if (!g_config.show_keys && len > 32) {
        printf("%s (%zu bytes): ", label, len);
        for (size_t i = 0; i < 16; i++) {
            printf("%02x", data[i]);
        }
        printf("...");
        for (size_t i = len - 16; i < len; i++) {
            printf("%02x", data[i]);
        }
        printf("\n");
    } else {
        printf("%s (%zu bytes): ", label, len);
        for (size_t i = 0; i < len && i < 64; i++) {
            printf("%02x", data[i]);
            if ((i + 1) % 32 == 0) printf("\n                   ");
        }
        if (len > 64) printf("... (truncated)");
        printf("\n");
    }
}

void print_algorithm_info(const char *alg_name, const char *type) {
    printf(COLOR_MAGENTA "Algorithm: " COLOR_RESET "%s (%s)\n", alg_name, type);
    
    if (strcmp(type, "KEM") == 0) {
        OQS_KEM *kem = OQS_KEM_new(alg_name);
        if (kem != NULL) {
            printf("  Public key size:  %zu bytes\n", kem->length_public_key);
            printf("  Secret key size:  %zu bytes\n", kem->length_secret_key);
            printf("  Ciphertext size:  %zu bytes\n", kem->length_ciphertext);
            printf("  Shared secret:    %zu bytes\n", kem->length_shared_secret);
            OQS_KEM_free(kem);
        }
    } else if (strcmp(type, "Signature") == 0) {
        OQS_SIG *sig = OQS_SIG_new(alg_name);
        if (sig != NULL) {
            printf("  Public key size:  %zu bytes\n", sig->length_public_key);
            printf("  Secret key size:  %zu bytes\n", sig->length_secret_key);
            printf("  Signature size:   %zu bytes\n", sig->length_signature);
            OQS_SIG_free(sig);
        }
    }
    printf("\n");
}

double get_time_diff(struct timespec start, struct timespec end) {
    double start_sec = start.tv_sec + start.tv_nsec / 1e9;
    double end_sec = end.tv_sec + end.tv_nsec / 1e9;
    return end_sec - start_sec;
}

void cleanup_and_exit(int exit_code) {
    OQS_destroy();
    exit(exit_code);
}

int compare_arrays(const uint8_t *a, const uint8_t *b, size_t len) {
    return memcmp(a, b, len) == 0;
}

void *safe_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        PRINT_ERROR("Memory allocation failed");
        cleanup_and_exit(1);
    }
    return ptr;
}

void safe_free(void *ptr) {
    if (ptr != NULL) {
        free(ptr);
    }
}

int is_kem_enabled(const char *alg_name) {
    return OQS_KEM_alg_is_enabled(alg_name);
}

int is_sig_enabled(const char *alg_name) {
    return OQS_SIG_alg_is_enabled(alg_name);
}

int test_kem_basic(const char *alg_name) {
    if (!is_kem_enabled(alg_name)) {
        PRINT_WARNING("KEM algorithm not enabled");
        return 0;
    }

    OQS_KEM *kem = OQS_KEM_new(alg_name);
    if (kem == NULL) {
        PRINT_ERROR("Failed to initialize KEM");
        return 0;
    }

    // Allocate memory
    uint8_t *public_key = safe_malloc(kem->length_public_key);
    uint8_t *secret_key = safe_malloc(kem->length_secret_key);
    uint8_t *ciphertext = safe_malloc(kem->length_ciphertext);
    uint8_t *shared_secret_e = safe_malloc(kem->length_shared_secret);
    uint8_t *shared_secret_d = safe_malloc(kem->length_shared_secret);

    // Key generation
    OQS_STATUS rc = OQS_KEM_keypair(kem, public_key, secret_key);
    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Key generation failed");
        goto cleanup;
    }

    // Encapsulation
    rc = OQS_KEM_encaps(kem, ciphertext, shared_secret_e, public_key);
    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Encapsulation failed");
        goto cleanup;
    }

    // Decapsulation
    rc = OQS_KEM_decaps(kem, shared_secret_d, ciphertext, secret_key);
    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Decapsulation failed");
        goto cleanup;
    }

    // Verify shared secrets match
    int success = compare_arrays(shared_secret_e, shared_secret_d, kem->length_shared_secret);

cleanup:
    safe_free(public_key);
    safe_free(secret_key);
    safe_free(ciphertext);
    safe_free(shared_secret_e);
    safe_free(shared_secret_d);
    OQS_KEM_free(kem);

    return success;
}

int test_sig_basic(const char *alg_name) {
    if (!is_sig_enabled(alg_name)) {
        PRINT_WARNING("Signature algorithm not enabled");
        return 0;
    }

    OQS_SIG *sig = OQS_SIG_new(alg_name);
    if (sig == NULL) {
        PRINT_ERROR("Failed to initialize signature scheme");
        return 0;
    }

    // Test message
    const char *message = "Hello, post-quantum world!";
    size_t message_len = strlen(message);

    // Allocate memory
    uint8_t *public_key = safe_malloc(sig->length_public_key);
    uint8_t *secret_key = safe_malloc(sig->length_secret_key);
    uint8_t *signature = safe_malloc(sig->length_signature);
    size_t signature_len;

    // Key generation
    OQS_STATUS rc = OQS_SIG_keypair(sig, public_key, secret_key);
    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Key generation failed");
        goto cleanup;
    }

    // Sign message
    rc = OQS_SIG_sign(sig, signature, &signature_len, (const uint8_t *)message, message_len, secret_key);
    if (rc != OQS_SUCCESS) {
        PRINT_ERROR("Signing failed");
        goto cleanup;
    }

    // Verify signature
    rc = OQS_SIG_verify(sig, (const uint8_t *)message, message_len, signature, signature_len, public_key);
    int success = (rc == OQS_SUCCESS);

cleanup:
    safe_free(public_key);
    safe_free(secret_key);
    safe_free(signature);
    OQS_SIG_free(sig);

    return success;
}