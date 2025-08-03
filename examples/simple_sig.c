#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <oqs/oqs.h>

/*
 * Simple Signature Example
 * 
 * This is a minimal example showing how to use liboqs for digital signatures.
 * Digital signatures provide authentication, integrity, and non-repudiation
 * for digital messages.
 */

int main(void) {
    printf("=== Simple liboqs Digital Signature Example ===\n\n");

    // Choose a post-quantum signature algorithm
    const char *sig_name = "ML-DSA-65";  // NIST standard (Dilithium3)
    
    printf("Using algorithm: %s\n", sig_name);
    
    // Check if the algorithm is available
    if (!OQS_SIG_alg_is_enabled(sig_name)) {
        printf("ERROR: %s is not enabled in this build of liboqs\n", sig_name);
        return 1;
    }

    // Initialize the signature algorithm
    OQS_SIG *sig = OQS_SIG_new(sig_name);
    if (sig == NULL) {
        printf("ERROR: Failed to initialize signature algorithm\n");
        return 1;
    }

    printf("Algorithm initialized successfully\n");
    printf("  Public key size:  %zu bytes\n", sig->length_public_key);
    printf("  Secret key size:  %zu bytes\n", sig->length_secret_key);
    printf("  Signature size:   %zu bytes\n\n", sig->length_signature);

    // Message to be signed
    const char *message = "Hello, quantum-resistant world! This message is authenticated with post-quantum cryptography.";
    size_t message_len = strlen(message);
    
    printf("Message to sign: \"%s\"\n", message);
    printf("Message length: %zu bytes\n\n", message_len);

    // Allocate memory for keys and signature
    uint8_t *public_key = malloc(sig->length_public_key);
    uint8_t *secret_key = malloc(sig->length_secret_key);
    uint8_t *signature = malloc(sig->length_signature);
    
    if (!public_key || !secret_key || !signature) {
        printf("ERROR: Memory allocation failed\n");
        return 1;
    }

    size_t signature_len;
    OQS_STATUS status;
    int overall_success = 1;  // Track overall success (1 = success, 0 = failure)

    // Step 1: Generate a key pair
    printf("Step 1: Generating key pair\n");
    status = OQS_SIG_keypair(sig, public_key, secret_key);
    if (status != OQS_SUCCESS) {
        printf("ERROR: Key generation failed\n");
        overall_success = 0;
        goto cleanup;
    }
    printf("✓ Key pair generated successfully\n\n");

    // Step 2: Sign the message
    printf("Step 2: Signing the message\n");
    status = OQS_SIG_sign(sig, signature, &signature_len, 
                         (const uint8_t *)message, message_len, secret_key);
    if (status != OQS_SUCCESS) {
        printf("ERROR: Signing failed\n");
        overall_success = 0;
        goto cleanup;
    }
    printf("✓ Message signed successfully\n");
    printf("  Signature length: %zu bytes\n", signature_len);
    printf("  Signature (first 32 bytes): ");
    for (size_t i = 0; i < 32 && i < signature_len; i++) {
        printf("%02x", signature[i]);
    }
    if (signature_len > 32) printf("...");
    printf("\n\n");

    // Step 3: Verify the signature
    printf("Step 3: Verifying the signature\n");
    status = OQS_SIG_verify(sig, (const uint8_t *)message, message_len,
                           signature, signature_len, public_key);
    if (status == OQS_SUCCESS) {
        printf("✓ SUCCESS: Signature is valid!\n");
        printf("✓ Message authentication confirmed\n");
    } else {
        printf("✗ FAILURE: Signature verification failed!\n");
        overall_success = 0;
        goto cleanup;
    }

    // Step 4: Test with a tampered message (should fail)
    printf("\nStep 4: Testing with tampered message\n");
    const char *tampered_message = "Hello, quantum-resistant world! This message has been tampered with.";
    size_t tampered_len = strlen(tampered_message);
    
    printf("Tampered message: \"%s\"\n", tampered_message);
    
    status = OQS_SIG_verify(sig, (const uint8_t *)tampered_message, tampered_len,
                           signature, signature_len, public_key);
    if (status != OQS_SUCCESS) {
        printf("✓ SUCCESS: Tampered message correctly rejected!\n");
        printf("✓ Message integrity protection working correctly\n");
    } else {
        printf("✗ FAILURE: Tampered message was incorrectly accepted!\n");
        overall_success = 0;
        goto cleanup;
    }

    // Step 5: Test with wrong public key (should fail)
    printf("\nStep 5: Testing with wrong public key\n");
    uint8_t *wrong_public_key = malloc(sig->length_public_key);
    uint8_t *dummy_secret_key = malloc(sig->length_secret_key);
    
    if (!wrong_public_key || !dummy_secret_key) {
        printf("ERROR: Memory allocation failed for test\n");
        overall_success = 0;
        goto cleanup;
    }
    
    // Generate a different key pair
    OQS_SIG_keypair(sig, wrong_public_key, dummy_secret_key);
    
    status = OQS_SIG_verify(sig, (const uint8_t *)message, message_len,
                           signature, signature_len, wrong_public_key);
    if (status != OQS_SUCCESS) {
        printf("✓ SUCCESS: Wrong public key correctly rejected!\n");
        printf("✓ Authentication protection working correctly\n");
    } else {
        printf("✗ FAILURE: Wrong public key was incorrectly accepted!\n");
        overall_success = 0;
    }
    
    free(wrong_public_key);
    free(dummy_secret_key);

    printf("\n=== Digital Signature Complete ===\n");
    printf("The digital signature provides:\n");
    printf("• Authentication: Proves the message came from the holder of the secret key\n");
    printf("• Integrity: Detects any changes to the message\n");
    printf("• Non-repudiation: Signer cannot deny having signed the message\n\n");

    printf("This signature is secure against:\n");
    printf("• Classical computer attacks\n");
    printf("• Quantum computer attacks (using Shor's algorithm)\n");
    printf("• Forgery attempts\n");
    printf("• Message tampering\n");

cleanup:
    // Clean up memory
    free(public_key);
    free(secret_key);
    free(signature);
    
    // Clean up liboqs objects
    OQS_SIG_free(sig);
    
    return overall_success ? 0 : 1;
}