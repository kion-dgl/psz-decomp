// FUN_overlay_15__021206a0 - readable. matched: src/ov015/FUN_overlay_15__021206a0.c
/* Compare two byte buffers lexicographically. */
#define OV_SELF_021206A0
#include "psz_ov015_a.h"

int WifiPlayA_MemCmp(const unsigned char *a, const unsigned char *b, int count) {
    int diff = 0;
    while (count-- > 0 && (diff = *a - *b) == 0) {
        a++;
        b++;
    }
    return diff;
}
