#ifndef DEMO_UTILS_H
#define DEMO_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <oqs/oqs.h>

// Color codes for terminal output
#define COLOR_RED     "\x1b[31m"
#define COLOR_GREEN   "\x1b[32m"
#define COLOR_YELLOW  "\x1b[33m"
#define COLOR_BLUE    "\x1b[34m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_CYAN    "\x1b[36m"
#define COLOR_RESET   "\x1b[0m"

// Utility macros
#define PRINT_SUCCESS(msg) printf(COLOR_GREEN "✓ " COLOR_RESET msg "\n")
#define PRINT_ERROR(msg) printf(COLOR_RED "✗ " COLOR_RESET msg "\n")
#define PRINT_INFO(msg) printf(COLOR_BLUE "ℹ " COLOR_RESET msg "\n")
#define PRINT_WARNING(msg) printf(COLOR_YELLOW "⚠ " COLOR_RESET msg "\n")

// Function declarations
void print_header(const char *title);
void print_separator(void);
void print_hex(const uint8_t *data, size_t len, const char *label);
void print_algorithm_info(const char *alg_name, const char *type);
double get_time_diff(struct timespec start, struct timespec end);
void cleanup_and_exit(int exit_code);
int compare_arrays(const uint8_t *a, const uint8_t *b, size_t len);

// Demo configuration
typedef struct {
    int verbose;
    int benchmark_iterations;
    int show_keys;
} demo_config_t;

extern demo_config_t g_config;

// Performance measurement
typedef struct {
    double keygen_time;
    double operation_time;  // encaps/sign time
    double verify_time;     // decaps/verify time
} perf_stats_t;

// Memory management helpers
void *safe_malloc(size_t size);
void safe_free(void *ptr);

// Algorithm availability checks
int is_kem_enabled(const char *alg_name);
int is_sig_enabled(const char *alg_name);

// Common test patterns
int test_kem_basic(const char *alg_name);
int test_sig_basic(const char *alg_name);

#endif // DEMO_UTILS_H