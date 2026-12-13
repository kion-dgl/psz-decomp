// FUN_overlay_12__0212a49c - readable. matched: src/ov012/FUN_overlay_12__0212a49c.c
/* Zero the trade grid cursor column, row, and focus-area fields. */
#define OV_SELF_0212A49C
#include "psz_ov012_b.h"

void CityFacB_TradeCursor_Reset(char *ctx)
{
    *OV_S32PTR((ctx + 0)) = 0;
    *OV_S32PTR((ctx + 4)) = 0;
    *OV_S32PTR((ctx + 8)) = 0;
}
