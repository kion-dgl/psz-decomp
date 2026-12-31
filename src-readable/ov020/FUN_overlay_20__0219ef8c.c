// FUN_overlay_20__0219ef8c - readable. matched: src/ov020/FUN_overlay_20__0219ef8c.c
/* Initialize static fixed-point parameters and spline waypoints for takeoff. */
#define OV_SELF_0219EF8C
#include "psz_ov020.h"

void BossReyburn_StaticInitTakeoffParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_TakeoffParam_FA74, 30720);
    Upper4_StaticFxParam_Init(g_BossReyburn_TakeoffParam_FA78, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_TakeoffParams, 90112);
    Upper4_StaticFxParam_Init(g_BossReyburn_TakeoffParam_FA80, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_TakeoffParam_FA70, 180224);
    vec3_set(&g_BossReyburn_TakeoffPt0, 0,20480,0);
    vec3_set(&g_BossReyburn_TakeoffPtStart, 20480,20480,0);
    vec3_set(&g_BossReyburn_TakeoffPt1, 40960,20480,0);
    vec3_set(&g_BossReyburn_TakeoffPt2, 81920,28672,0);
    vec3_set(&g_BossReyburn_TakeoffPt3, 245760,28672,0);
    Upper4_StaticFxParam_Init(g_BossReyburn_TakeoffParam_FA84, -122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_TakeoffParam_FA7C, 20480);
    Upper4_StaticFxParam_Init(g_BossReyburn_TakeoffParam_FA88, 102);
}
