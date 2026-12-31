// FUN_overlay_31__0219c8f4 - readable. matched: src/ov031/FUN_overlay_31__0219c8f4.c
/* Static initializer for the 5x5 arena grid cell spacing and centered world origin. */
#define OV_SELF_0219C8F4
#include "psz_ov031.h"

void BossMother_StaticInitGridOrigin(void)
{
    int origin_x, neg_col, origin_y, origin_z, neg_row;

    Upper4_StaticFxParam_Init(g_BossMother_GridScaleCol, 16384);
    Upper4_StaticFxParam_Init(g_BossMother_GridScaleRow, 16384);
    Upper4_StaticFxParam_Init(&neg_row, -BOSS_MOTHER_FX_TWO);
    Upper4_StaticFxParam_Init(&origin_y, 0);
    Upper4_StaticFxParam_Init(&neg_col, -BOSS_MOTHER_FX_TWO);
    Fx32_MulToDst(&origin_x, g_BossMother_GridScaleCol, &neg_col);
    Fx32_MulToDst(&origin_z, g_BossMother_GridScaleRow, &neg_row);
    Vec3_CopyFromPtrs(g_BossMother_GridOrigin, &origin_x, &origin_y, &origin_z);
}
