<!-- SPDX-License-Identifier: Apache-2.0 -->
# ESP-IDF environmental cache gate

Add this directory as an optional component and include `m3_fresh.h`. Evaluate an authorized host cache entry on each display tick. Supply its original `esp_timer_get_time()` sample time, the last successfully served sample time or -1 initially, and the exclusive TTL, all in microseconds. Require the same boot and source. Reset the cache across restarts and revocation. Persist a new timestamp only after successful local delivery. `M3_REUSED` is the same measurement and must retain its original lineage. `M3_WITHHELD` supplies no value.

The caller must supply current scope and purpose authorization. This optional example starts no collection and provides no publication authority.

## Offline check

Run `sh examples/m3-vt/check.sh` from a [pinned source checkout](https://github.com/espressif/esp-idf/tree/8b02bb0caf82d78220da9e776d8fba8aa391f375) containing this example. Alternatively, pass the SDK checkout path as the first argument to `check.sh`. Requires a host compiler, `sha256sum` and original source line endings.

The check verifies the timer header and component registration source, uses stand-ins for board-only type declarations and drives a synthetic monotonic clock. No ESP-IDF target build, radio or sensor access occurs.
