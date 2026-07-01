
#ifndef __TEST_UTILS_H__
#define __TEST_UTILS_H__

#include <stdio.h>   /* printf */
#include <stdlib.h>  /* exit   */
#include <string.h>  /* strcmp */
#include <assert.h>  /* assert */

/* ------------ Terminal Color Macros ------------ */
#define GREEN   "\033[0;32m"
#define RED     "\033[0;31m"
#define RESET   "\033[0m"
#define PASS    GREEN "PASS" RESET
#define FAIL    RED "FAIL" RESET

/* ------------ Global Test Counters ------------ */
static int g_total = 0;
static int g_pass = 0;
static int g_fail = 0;

/* ------------ Core Test Assertion Macros ------------ */

#define ASSERT_TRUE(expr) do { \
    ++g_total; \
    if (expr) { ++g_pass; } \
    else { \
        ++g_fail; \
        printf(FAIL " ASSERT_TRUE failed: %s (line %d)\n", #expr, __LINE__); \
    } \
} while (0)

#define ASSERT_FALSE(expr) do { \
    ++g_total; \
    if (!(expr)) { ++g_pass; } \
    else { \
        ++g_fail; \
        printf(FAIL " ASSERT_FALSE failed: %s (line %d)\n", #expr, __LINE__); \
    } \
} while (0)

#define ASSERT_EQ_INT(actual, expected) do { \
    ++g_total; \
    if ((actual) == (expected)) { ++g_pass; } \
    else { \
        ++g_fail; \
        printf(FAIL " ASSERT_EQ_INT failed: %s != %s (got %d, expected %d) (line %d)\n", \
            #actual, #expected, (actual), (expected), __LINE__); \
    } \
} while (0)

#define ASSERT_EQ_PTR(actual, expected) do { \
    ++g_total; \
    if ((actual) == (expected)) { ++g_pass; } \
    else { \
        ++g_fail; \
        printf(FAIL " ASSERT_EQ_PTR failed: %s != %s (got %p, expected %p) (line %d)\n", \
            #actual, #expected, (void*)(actual), (void*)(expected), __LINE__); \
    } \
} while (0)

#define ASSERT_STR_EQ(actual, expected) do { \
    ++g_total; \
    if (strcmp((actual), (expected)) == 0) { ++g_pass; } \
    else { \
        ++g_fail; \
        printf(FAIL " ASSERT_STR_EQ failed: \"%s\" != \"%s\" (line %d)\n", \
            (actual), (expected), __LINE__); \
    } \
} while (0)
#define ASSERT_EQ_SIZE(actual, expected) do { \
    ++g_total; \
    if ((actual) == (expected)) { ++g_pass; } \
    else { \
        ++g_fail; \
        printf(FAIL " ASSERT_EQ_SIZE failed: %s != %s (got %lu, expected %lu) (line %d)\n", \
            #actual, #expected, (unsigned long)(actual), (unsigned long)(expected), __LINE__); \
    } \
} while (0)

/* ------------ Test Execution Macros ------------ */

#define RUN_TEST(test_fn) do { \
    printf("[RUNNING] %-30s\n", #test_fn); \
    test_fn(); \
} while (0)

#define TEST_SUMMARY() do { \
    printf("\n================= TEST SUMMARY =================\n"); \
    printf("Total: %d | " GREEN "Passed: %d" RESET " | " RED "Failed: %d" RESET "\n", \
        g_total, g_pass, g_fail); \
    printf("================================================\n\n"); \
} while (0)

#define RESET_SUMMARY() do { \
    g_total = 0; g_pass = 0; g_fail = 0; \
} while (0)

#endif /* __TEST_UTILS_H__ */
