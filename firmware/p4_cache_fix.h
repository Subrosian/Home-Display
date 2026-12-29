// Works around an ESP32-P4 hardware problem that crashes the board at random, mostly
// about 2 s after power-on ("Store access fault" in prvInitialiseNewTask).
// ESP-IDF 6.1 sets the L1 data cache to random arbitration, which can livelock the two
// cores. Espressif confirmed it and calls going back to 0 (round-robin) the safest option:
// https://github.com/espressif/esp-idf/issues/19369
// Remove this file once ESPHome uses an ESP-IDF version with an official fix.
#pragma once
// A header on purpose: as a .cpp the linker drops it, because nothing calls into it.
#include "hal/cache_ll.h"

// Runs before the RTOS starts, which is when the crash usually happens.
__attribute__((constructor(101), used)) static void p4_l1_dcache_round_robin() {
  cache_ll_preload_set_strategy(1, CACHE_TYPE_DATA, CACHE_LL_ID_ALL, CACHE_LL_PRELOAD_UNTIL_FETCH_DONE);
}
