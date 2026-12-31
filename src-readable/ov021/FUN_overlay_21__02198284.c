// FUN_overlay_21__02198284 - readable. matched: src/ov021/FUN_overlay_21__02198284.c
/* Reset an ink trail record's vectors to zero and clear its handle and state words. */
#define OV_SELF_02198284
#include "psz_ov021.h"

void BossOctoDiablo_InkTrailReset(unsigned int *trail)
{
    OV021_UVEC_AT(trail, 0) = OV021_ZERO_VEC_RAW_U;
    OV021_UVEC_AT(trail, 12) = OV021_ZERO_VEC_RAW_U;
    OV021_UVEC_AT(trail, 24) = OV021_ZERO_VEC_RAW_U;
    trail[9] = BOSS_OCTO_INVALID_HANDLE;
    trail[10] = BOSS_OCTO_INVALID_HANDLE;
    trail[11] = 0;
    trail[12] = 0;
}
