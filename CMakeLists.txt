cmake_minimum_required(VERSION 3.10)
project(liboqs-demo 
    VERSION 1.0.0 
    DESCRIPTION "Comprehensive liboqs demonstration project"
    LANGUAGES C)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall -Wextra -Wpedantic")
set(CMAKE_C_FLAGS_RELEASE "-O3 -DNDEBUG")

# Find liboqs
find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBOQS REQUIRED liboqs)

# Find OpenSSL (required by liboqs)
find_package(OpenSSL REQUIRED)

# Include directories
include_directories(include)
include_directories(${LIBOQS_INCLUDE_DIRS})

# Link directories
link_directories(${LIBOQS_LIBRARY_DIRS})

# Common library for utilities
add_library(demo_utils STATIC src/utils.c)
target_link_libraries(demo_utils ${LIBOQS_LIBRARIES} OpenSSL::SSL OpenSSL::Crypto)

# Main demo executables
add_executable(kem_demo src/kem_demo.c)
target_link_libraries(kem_demo demo_utils ${LIBOQS_LIBRARIES} OpenSSL::SSL OpenSSL::Crypto)

add_executable(sig_demo src/sig_demo.c)
target_link_libraries(sig_demo demo_utils ${LIBOQS_LIBRARIES} OpenSSL::SSL OpenSSL::Crypto)

add_executable(hybrid_demo src/hybrid_demo.c)
target_link_libraries(hybrid_demo demo_utils ${LIBOQS_LIBRARIES} OpenSSL::SSL OpenSSL::Crypto)

add_executable(benchmark src/benchmark.c)
target_link_libraries(benchmark demo_utils ${LIBOQS_LIBRARIES} OpenSSL::SSL OpenSSL::Crypto)

# Simple examples
add_executable(simple_kem examples/simple_kem.c)
target_link_libraries(simple_kem ${LIBOQS_LIBRARIES} OpenSSL::SSL OpenSSL::Crypto)

add_executable(simple_sig examples/simple_sig.c)
target_link_libraries(simple_sig ${LIBOQS_LIBRARIES} OpenSSL::SSL OpenSSL::Crypto)

# Tests
enable_testing()
add_executable(test_integration tests/test_integration.c)
target_link_libraries(test_integration demo_utils ${LIBOQS_LIBRARIES} OpenSSL::SSL OpenSSL::Crypto)
add_test(NAME integration_test COMMAND test_integration)

# Install targets
install(TARGETS 
    kem_demo sig_demo hybrid_demo benchmark 
    simple_kem simple_sig test_integration
    DESTINATION bin)

# Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "liboqs found: ${LIBOQS_FOUND}")
message(STATUS "liboqs version: ${LIBOQS_VERSION}")
message(STATUS "liboqs libraries: ${LIBOQS_LIBRARIES}")
message(STATUS "liboqs include dirs: ${LIBOQS_INCLUDE_DIRS}")
message(STATUS "OpenSSL found: ${OPENSSL_FOUND}")
message(STATUS "OpenSSL version: ${OPENSSL_VERSION}")
message(STATUS "OpenSSL libraries: ${OPENSSL_LIBRARIES}")