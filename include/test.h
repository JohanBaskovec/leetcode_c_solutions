// Minimal test helpers. No dependencies, header-only.
#pragma once

#include <stdio.h>
#include <string.h>

static int lc_checks = 0;
static int lc_failures = 0;

#define LC_FAIL_(fmt, ...)                                                     \
    (lc_failures++, fprintf(stderr, "%s:%d: FAIL: " fmt "\n", __FILE__,        \
                            __LINE__ __VA_OPT__(, ) __VA_ARGS__))

#define EXPECT_TRUE(cond)                                                      \
    do {                                                                       \
        lc_checks++;                                                           \
        if (!(cond)) {                                                         \
            LC_FAIL_("%s", #cond);                                             \
        }                                                                      \
    } while (0)

#define EXPECT_FALSE(cond)                                                     \
    do {                                                                       \
        lc_checks++;                                                           \
        if (cond) {                                                            \
            LC_FAIL_("%s", #cond);                                             \
        }                                                                      \
    } while (0)

// works with integers of any size
#define EXPECT_INT_EQ(actual, expected)                                        \
    do {                                                                       \
        lc_checks++;                                                           \
        auto lc_a_ = (actual);                                                 \
        auto lc_e_ = (expected);                                               \
        if (lc_a_ != lc_e_) {                                                  \
            LC_FAIL_("%s == %s", #actual, #expected);                          \
            fprintf(stderr, "    actual:   %lld\n    expected: %lld\n",        \
                    (long long)lc_a_, (long long)lc_e_);                       \
        }                                                                      \
    } while (0)

// works with float and double
#define EXPECT_FLOAT_EQ(actual, expected)                                      \
    do {                                                                       \
        lc_checks++;                                                           \
        auto lc_a_ = (actual);                                                 \
        auto lc_e_ = (expected);                                               \
        if (lc_a_ != lc_e_) {                                                  \
            LC_FAIL_("%s == %s", #actual, #expected);                          \
            fprintf(stderr, "    actual:   %lf\n    expected: %lf\n", lc_a_,     \
                    lc_e_);                                                    \
        }                                                                      \
    } while (0)


#define EXPECT_STR_EQ(actual, expected)                                         \
    do {                                                                       \
        lc_checks++;                                                           \
        const char *lc_a_ = (actual);                                          \
        const char *lc_e_ = (expected);                                        \
        if (!lc_a_ || !lc_e_ || strcmp(lc_a_, lc_e_) != 0) {                   \
            LC_FAIL_("%s == %s", #actual, #expected);                          \
            fprintf(stderr, "    actual:   \"%s\"\n    expected: \"%s\"\n",    \
                    lc_a_ ? lc_a_ : "(null)", lc_e_ ? lc_e_ : "(null)");       \
        }                                                                      \
    } while (0)

#define EXPECT_ARRAY_EQ(actual, actual_len, expected, expected_len)            \
    do {                                                                       \
        lc_checks++;                                                           \
        if ((actual_len) != (expected_len)) {                                  \
            LC_FAIL_("length of %s: %d != %d", #actual, (int)(actual_len),     \
                     (int)(expected_len));                                     \
            break;                                                             \
        }                                                                      \
        for (int lc_i_ = 0; lc_i_ < (int)(expected_len); lc_i_++) {            \
            if ((actual)[lc_i_] != (expected)[lc_i_]) {                        \
                LC_FAIL_("%s[%d]: %lld != %lld", #actual, lc_i_,               \
                         (long long)(actual)[lc_i_],                           \
                         (long long)(expected)[lc_i_]);                        \
                break;                                                         \
            }                                                                  \
        }                                                                      \
    } while (0)

// Put at the end of main(): prints a summary, returns non-zero on failure.
#define TEST_REPORT()                                                          \
    do {                                                                       \
        printf("%s: %d/%d checks passed\n", lc_failures ? "FAILED" : "OK",     \
               lc_checks - lc_failures, lc_checks);                            \
        return lc_failures ? 1 : 0;                                            \
    } while (0)
