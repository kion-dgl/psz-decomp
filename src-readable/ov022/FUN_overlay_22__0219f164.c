// FUN_overlay_22__0219f164 - readable. matched: src/ov022/FUN_overlay_22__0219f164.c
/* Copy 4 bytes of Mobius state command payload into a network packet. */
#define OV_SELF_0219F164
#include "psz_ov022.h"

void BossMech_NetCopyCmd4A(signed char *dst, signed char *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}
