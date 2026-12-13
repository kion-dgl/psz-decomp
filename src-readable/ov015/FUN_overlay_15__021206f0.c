// FUN_overlay_15__021206f0 - readable. matched: src/ov015/FUN_overlay_15__021206f0.c
/* Poll a socket descriptor set with a timeout via SOC_Poll. */
#define OV_SELF_021206F0
#include "psz_ov015_a.h"

int WifiPlayA_SockSelect(int a, const long long *b, int c, int d, const int *tv) {
    long long fd_set_copy = *b;
    unsigned long long ticks = 0;

    ticks += ((unsigned long long)((long long)tv[0] * 0x01ff6210LL)) >> 6;
    ticks += ((unsigned long long)((long long)tv[1] * 0x01ff6210LL)) >> 6;
    return SOC_Poll(&fd_set_copy, 1, ticks);
}
