#ifndef TETRIS_TEST_UTIL_H
#define TETRIS_TEST_UTIL_H

#include <stdio.h>

static int g_testFailures = 0;
static int g_testChecks = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        g_testChecks++;                                                      \
        if (!(cond)) {                                                       \
            g_testFailures++;                                                \
            fprintf(stderr, "  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                    \
    } while (0)

#define CHECK_INT(actual, expected)                                          \
    do {                                                                     \
        long long a_ = (long long)(actual);                                  \
        long long e_ = (long long)(expected);                                \
        g_testChecks++;                                                      \
        if (a_ != e_) {                                                      \
            g_testFailures++;                                                \
            fprintf(stderr, "  FAIL %s:%d: %s == %s (%lld != %lld)\n",        \
                    __FILE__, __LINE__, #actual, #expected, a_, e_);         \
        }                                                                    \
    } while (0)

#define TEST_REPORT(name)                                                    \
    do {                                                                     \
        if (g_testFailures != 0) {                                           \
            fprintf(stderr, "%s: %d/%d checks FAILED\n", name,               \
                    g_testFailures, g_testChecks);                           \
            return 1;                                                        \
        }                                                                    \
        printf("%s: OK (%d checks)\n", name, g_testChecks);                  \
        return 0;                                                            \
    } while (0)

#endif /* TETRIS_TEST_UTIL_H */