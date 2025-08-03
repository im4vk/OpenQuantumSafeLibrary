#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <oqs/oqs.h>

/*
 * Simple KEM Example
 * 
 * This is a minimal example showing how to use liboqs for key encapsulation.
 * Key Encapsulation Mechanisms (KEMs) allow two parties to establish a 
 * shared secret key over an insecure channel.
 */

int main(void) {
    printf("=== Simple liboqs KEM Example ===\n\n");

    // Choose a post-quantum KEM algorithm
    const char *kem_name = "ML-KEM-768";  // NIST standard (Kyber-768)
    
    printf("Using algorithm: %s\n", kem_name);
    
    // Check if the algorithm is available
    if (!OQS_KEM_alg_is_enabled(kem_name)) {
        printf("ERROR: %s is not enabled in this build of liboqs\n", kem_name);
        return 1;
    }

    // Initialize the KEM algorithm
    OQS_KEM *kem = OQS_KEM_new(kem_name);
    if (kem == NULL) {
        printf("ERROR: Failed to initialize KEM algorithm\n");
        return 1;
    }

    printf("Algorithm initialized successfully\n");
    printf("  Public key size:  %zu bytes\n", kem->length_public_key);
    printf("  Secret key size:  %zu bytes\n", kem->length_secret_key);
    printf("  Ciphertext size:  %zu bytes\n", kem->length_ciphertext);
    printf("  Shared secret:    %zu bytes\n\n", kem->length_shared_secret);

    // Allocate memory for keys and ciphertext
    uint8_t *public_key = malloc(kem->length_public_key);
    uint8_t *secret_key = malloc(kem->length_secret_key);
    uint8_t *ciphertext = malloc(kem->length_ciphertext);
    uint8_t *shared_secret_alice = malloc(kem->length_shared_secret);
    uint8_t *shared_secret_bob = malloc(kem->length_shared_secret);

    if (!public_key || !secret_key || !ciphertext || 
        !shared_secret_alice || !shared_secret_bob) {
        printf("ERROR: Memory allocation failed\n");
        return 1;
    }

    // Step 1: Bob generates a key pair
    printf("Step 1: Bob generates a key pair\n");
    OQS_STATUS status = OQS_KEM_keypair(kem, public_key, secret_key);
    if (status != OQS_SUCCESS) {
        printf("ERROR: Key generation failed\n");
        goto cleanup;
    }
    printf("✓ Key pair generated successfully\n\n");

    // Step 2: Alice encapsulates a secret using Bob's public key
    printf("Step 2: Alice encapsulates a shared secret\n");
    status = OQS_KEM_encaps(kem, ciphertext, shared_secret_alice, public_key);
    if (status != OQS_SUCCESS) {
        printf("ERROR: Encapsulation failed\n");
        goto cleanup;
    }
    printf("✓ Shared secret encapsulated successfully\n");
    printf("  Alice's shared secret: ");
    for (size_t i = 0; i < 16; i++) {  // Print first 16 bytes
        printf("%02x", shared_secret_alice[i]);
    }
    printf("...\n\n");

    // Step 3: Bob decapsulates the shared secret using his secret key
    printf("Step 3: Bob decapsulates the shared secret\n");
    status = OQS_KEM_decaps(kem, shared_secret_bob, ciphertext, secret_key);
    if (status != OQS_SUCCESS) {
        printf("ERROR: Decapsulation failed\n");
        goto cleanup;
    }
    printf("✓ Shared secret decapsulated successfully\n");
    printf("  Bob's shared secret:   ");
    for (size_t i = 0; i < 16; i++) {  // Print first 16 bytes
        printf("%02x", shared_secret_bob[i]);
    }
    printf("...\n\n");

    // Step 4: Verify that both parties have the same shared secret
    printf("Step 4: Verification\n");
    if (memcmp(shared_secret_alice, shared_secret_bob, kem->length_shared_secret) == 0) {
        printf("✓ SUCCESS: Both parties have the same shared secret!\n");
        printf("✓ Key exchange completed successfully\n");
    } else {
        printf("✗ FAILURE: Shared secrets don't match!\n");
        goto cleanup;
    }

    printf("\n=== Key Exchange Complete ===\n");
    printf("Alice and Bob now share a secret key that can be used for:\n");
    printf("• Symmetric encryption (AES)\n");
    printf("• Message authentication (HMAC)\n");
    printf("• Further key derivation\n");
    printf("• Any application requiring a shared secret\n\n");

    printf("This key exchange is secure against:\n");
    printf("• Classical computer attacks\n");
    printf("• Quantum computer attacks (using Shor's algorithm)\n");
    printf("• Future cryptanalytic advances\n");

cleanup:
    // Clean up memory
    free(public_key);
    free(secret_key);
    free(ciphertext);
    free(shared_secret_alice);
    free(shared_secret_bob);
    
    // Clean up liboqs objects
    OQS_KEM_free(kem);
    
    return (status == OQS_SUCCESS) ? 0 : 1;
}