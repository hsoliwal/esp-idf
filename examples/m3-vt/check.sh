#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
sdk=$(CDPATH= cd -- "${1:-$here/../..}" && pwd)
(cd "$sdk" && sha256sum -c -) <<'PINS'
8bc10e743876d8d158e0b00977d489c15c98e8869dac0963eef275135a3d9361  components/esp_timer/include/esp_timer.h
a218c928bd7696332001a0cbae97f0c6d8d3c74faed8f3abb8a19da16276e2fa  tools/cmake/component.cmake
PINS
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
printf '%s\n' 'typedef int esp_err_t;' > "$tmp/esp_err.h"
printf '%s\n' 'typedef void *esp_etm_event_handle_t;' > "$tmp/esp_etm.h"
: > "$tmp/sdkconfig.h"
grep -q '^function(idf_component_register)' "$sdk/tools/cmake/component.cmake"
cc -std=c11 -Wall -Wextra -Werror -I"$tmp" -isystem "$sdk/components/esp_timer/include" "$here/test.c" -o "$tmp/check"
"$tmp/check"
echo "PASS ESP_IDF synthetic host checks"
