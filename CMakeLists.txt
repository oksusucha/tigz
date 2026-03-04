cmake_minimum_required(VERSION 3.14)
project(tigz VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Coverage support
option(TIGZ_COVERAGE "Enable gcov coverage" OFF)
if(TIGZ_COVERAGE)
    add_compile_options(--coverage)
    add_link_options(--coverage)
endif()

# Sanitizer support
option(TIGZ_SANITIZE "Enable ASan + UBSan" OFF)
if(TIGZ_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

# TODO: add library target after E1
# add_library(tigz ...)

# --- Tests ---
enable_testing()

# Unity library
add_library(unity STATIC tests/unity/unity.c)
target_include_directories(unity PUBLIC tests/unity)

# Unity-based tests
function(tz_add_unity_test name src)
    add_executable(${name} ${src})
    target_link_libraries(${name} unity)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

# Custom harness tests
function(tz_add_harness_test name src)
    add_executable(${name} ${src})
    target_include_directories(${name} PRIVATE tests/harness)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

# Sample tests
tz_add_unity_test(test_sample_unity tests/test_sample_unity.c)
tz_add_harness_test(test_sample_harness tests/test_sample_harness.c)

# Private tests (if available)
if(EXISTS "${CMAKE_SOURCE_DIR}/tests/private/CMakeLists.txt")
    add_subdirectory(tests/private)
endif()
