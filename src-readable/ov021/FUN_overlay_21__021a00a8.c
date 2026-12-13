// FUN_overlay_21__021a00a8 - readable. matched: src/ov021/FUN_overlay_21__021a00a8.c
/* Initialize static fixed-point tuning parameters and vectors for the main Octo Diablo actor. */
#define OV_SELF_021A00A8
#include "psz_ov021.h"

void BossOctoDiablo_InitActorParams(void)
{
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11c8, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11f0, 0x1e000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11cc, 0x7000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11d0, 0x11000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11c4, 0x800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1220, 0x19000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a121c, 0x1800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1218, 0x2000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1214, 0x1800);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1210, 0x1000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a120c, 0x1333);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a1208, 0x1e000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a1204, 0x5000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a1200, 0x2000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a11fc, 0x3000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a11f8, 0xcd);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11f4, 0xccd);
    vec3_set(&g_BossOctoDiablo_VecParam_021a1224, 0, 0xcd, 0);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11ec, 0x2000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11e8, -0x5000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11e0, 0x2000);
    vec3_set(&g_BossOctoDiablo_VecParam_021a1230, 0x1429, 0x1429, 0x1429);
    vec3_set(&g_BossOctoDiablo_VecParam_021a123c, 0x555, 0x555, 0x1000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a11d4, 0x9000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_FxTable_021a11c0, 0x1000);
    Upper4_StaticFxParam_Init(g_BossOctoDiablo_StaticParam_021a11e4, 0x1ccd);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a11dc, 0x2000);
    Upper4_StaticFxParam_Init(&g_BossOctoDiablo_FxParam_021a11d8, 0x2000);
}
