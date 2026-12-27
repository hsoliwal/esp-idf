// SPDX-License-Identifier: Apache-2.0
#include "m3_fresh.h"
#include <assert.h>
static int calls;
static int64_t clock_us;
int64_t esp_timer_get_time(void) { ++calls; return clock_us; }
int main(void) {
    assert(m3_fresh(false, true, 100, -1, 45) == M3_WITHHELD);
    assert(m3_fresh(true, false, 100, -1, 45) == M3_WITHHELD && !calls);
    clock_us = 99;
    assert(m3_fresh(true, true, 100, -1, 45) == M3_WITHHELD);
    clock_us = 100;
    assert(m3_fresh(true, true, 100, -1, 45) == M3_NEW);
    clock_us = 144;
    assert(m3_fresh(true, true, 100, 100, 45) == M3_REUSED);
    assert(m3_fresh(true, true, 99, 100, 45) == M3_WITHHELD);
    clock_us = 145;
    assert(m3_fresh(true, true, 100, 100, 45) == M3_WITHHELD);
    clock_us = INT64_MAX;
    assert(m3_fresh(true, true, 0, -1, INT64_MAX) == M3_WITHHELD);
}
