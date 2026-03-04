#ifndef TZ_TEST_HARNESS_H
#define TZ_TEST_HARNESS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Counters */
static int tz_th_total;
static int tz_th_failed;

/* Simulated failure support */
static int tz_th_fail_after;  /* fail malloc after N calls, 0 = disabled */
static int tz_th_alloc_count;

static void tz_th_reset(void) {
    tz_th_total = 0;
    tz_th_failed = 0;
    tz_th_fail_after = 0;
    tz_th_alloc_count = 0;
}

/* Simulated malloc — returns NULL after N allocations */
static void *tz_th_malloc(size_t n) {
    if (tz_th_fail_after > 0 && ++tz_th_alloc_count >= tz_th_fail_after) {
        return NULL;
    }
    return malloc(n);
}

static void tz_th_free(void *p) { free(p); }

/* Assertion macros */
#define TZ_TH_ASSERT(cond, msg) do {            \
    tz_th_total++;                               \
    if (!(cond)) {                               \
        tz_th_failed++;                          \
        fprintf(stderr, "  FAIL %s:%d: %s\n",   \
                __FILE__, __LINE__, (msg));       \
    }                                            \
} while (0)

#define TZ_TH_ASSERT_EQ(a, b) \
    TZ_TH_ASSERT((a) == (b), #a " != " #b)

#define TZ_TH_ASSERT_NE(a, b) \
    TZ_TH_ASSERT((a) != (b), #a " == " #b)

/* OOM loop — run func with malloc failing at each successive call */
#define TZ_TH_OOM_LOOP(func) do {               \
    for (int _i = 1; _i < 512; _i++) {           \
        tz_th_fail_after = _i;                   \
        tz_th_alloc_count = 0;                   \
        int _rc = (func);                        \
        if (_rc == 0) break; /* succeeded */     \
    }                                            \
    tz_th_fail_after = 0;                        \
} while (0)

/* Summary */
static int tz_th_summary(const char *name) {
    printf("%s: %d/%d passed\n", name, tz_th_total - tz_th_failed, tz_th_total);
    return tz_th_failed ? 1 : 0;
}

#endif /* TZ_TEST_HARNESS_H */
