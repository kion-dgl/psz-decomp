// FUN_overlay_21__02197f80 - readable. matched: src/ov021/FUN_overlay_21__02197f80.c
/* Initialize an ink trail record to zero vectors and sentinel handles, returning self. */
#define OV_SELF_02197F80
#include "psz_ov021.h"

void *BossOctoDiablo_InkTrailCtor(unsigned int *trail)
{
    OV021_UVEC_AT(trail, 0) = OV021_ZERO_VEC_U;
    OV021_UVEC_AT(trail, 12) = OV021_ZERO_VEC_U;
    OV021_UVEC_AT(trail, 24) = OV021_ZERO_VEC_U;
    trail[9] = BOSS_OCTO_INVALID_HANDLE;
    trail[10] = BOSS_OCTO_INVALID_HANDLE;
    trail[11] = 0;
    trail[12] = 0;
    return trail;
}
