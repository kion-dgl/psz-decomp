// FUN_overlay_15__02137084 - readable. matched: src/ov015/FUN_overlay_15__02137084.c
/* Return length of a NUL-terminated byte string bounded by max. */
#define OV_SELF_02137084
#include "psz_ov015_b.h"

int WifiPlayB_StrnlenU8(const unsigned char *p, int max) {
    int i;
    for (i = 0; i < max; i++) {
        if (p[i] == 0)
            break;
    }
    return i;
}
