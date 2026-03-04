/* Custom harness — for anomaly / OOM / fuzz testing */
#include "tz_test.h"

static int dummy_alloc_and_free(void) {
    void *p = tz_th_malloc(64);
    if (!p) return -1;
    tz_th_free(p);
    return 0;
}

int main(void) {
    tz_th_reset();

    /* Basic assertion */
    TZ_TH_ASSERT_EQ(1, 1);

    /* OOM loop: verify graceful failure at every allocation point */
    TZ_TH_OOM_LOOP(dummy_alloc_and_free());

    return tz_th_summary("sample_harness");
}
