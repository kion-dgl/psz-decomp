// FUN_overlay_21__0219ab04 - readable. matched: src/ov021/FUN_overlay_21__0219ab04.c
/* Construct a tentacle sub-controller with its vtable, sentinel handles, and default vectors. */
#define OV_SELF_0219AB04
#include "psz_ov021.h"

void *BossOctoDiablo_TentacleCtor(unsigned int *tentacle)
{
    tentacle[0] = OV021_ADDR_U32(g_BossOctoDiablo_TentacleVtable);
    tentacle[1] = 0;
    tentacle[2] = BOSS_OCTO_INVALID_HANDLE;
    tentacle[3] = 0;
    tentacle[4] = BOSS_OCTO_INVALID_HANDLE;
    tentacle[5] = BOSS_OCTO_INVALID_HANDLE;
    tentacle[6] = BOSS_OCTO_INVALID_HANDLE;
    tentacle[7] = 0;
    tentacle[8] = 0;
    tentacle[9] = 0;
    tentacle[10] = BOSS_OCTO_INVALID_HANDLE;
    tentacle[11] = BOSS_OCTO_INVALID_HANDLE;
    tentacle[12] = BOSS_OCTO_INVALID_HANDLE;
    tentacle[13] = 0;
    tentacle[14] = 0;
    tentacle[15] = 0;
    tentacle[16] = OV021_FX_ZERO_U32;
    tentacle[17] = OV021_FX_ZERO_U32;
    tentacle[18] = OV021_FX_ZERO_U32;
    OV021_U16_TABLE_AT(tentacle, 38) = 0;
    OV021_U16_TABLE_AT(tentacle, 39) = 0;
    OV021_U16_TABLE_AT(tentacle, 40) = 0;
    OV021_U16_TABLE_AT(tentacle, 41) = 0;
    OV021_U16_TABLE_AT(tentacle, 42) = 0;
    OV021_U16_TABLE_AT(tentacle, 43) = 0;
    tentacle[22] = 0;
    tentacle[23] = 0;
    OV021_UVEC_AT(tentacle, 96) = OV021_ZERO_VEC_U;
    tentacle[30] = 0;
    tentacle[31] = BOSS_OCTO_INVALID_HANDLE;
    tentacle[32] = 0;
    tentacle[33] = 0;
    tentacle[34] = 0;
    tentacle[35] = 0;
    tentacle[36] = 0;
    tentacle[37] = 0;
    tentacle[38] = 0;
    tentacle[39] = 0;
    tentacle[40] = 0;
    tentacle[41] = 0;
    tentacle[42] = 0;
    tentacle[43] = 0;
    tentacle[44] = 0;
    tentacle[45] = 0;
    tentacle[46] = 0;
    return tentacle;
}
