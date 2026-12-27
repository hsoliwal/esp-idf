// SPDX-License-Identifier: Apache-2.0
#ifndef M3_FRESH_H
#define M3_FRESH_H
#include <stdint.h>
#include <stdbool.h>
#include "esp_timer.h"

enum m3_tick { M3_WITHHELD, M3_NEW, M3_REUSED };
/** Host passes the current boot's latest approved environmental observation.
 * Preserve its sample time across repeated display ticks. */
static inline enum m3_tick m3_fresh(bool approved, bool same_boot, int64_t observed_us,
                                    int64_t last_served_us, int64_t ttl_us)
{
    if (!approved || !same_boot || observed_us < 0 || ttl_us <= 0 ||
        last_served_us < -1 || observed_us < last_served_us) return M3_WITHHELD;
    const int64_t now = esp_timer_get_time();
    if (now < observed_us || now - observed_us >= ttl_us) return M3_WITHHELD;
    return last_served_us == observed_us ? M3_REUSED : M3_NEW;
}
#endif
