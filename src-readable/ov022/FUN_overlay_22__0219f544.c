// FUN_overlay_22__0219f544 - readable. matched: src/ov022/FUN_overlay_22__0219f544.c
/* Zero a 4-byte anchor coordinate payload. */
#define OV_SELF_0219F544
#include "psz_ov022.h"

void BossMech_NetZeroCoords4(char *p)
{
    *(char *)(p + 0) = 0;
    *(char *)(p + 1) = 0;
    *(char *)(p + 2) = 0;
    *(char *)(p + 3) = 0;
}
