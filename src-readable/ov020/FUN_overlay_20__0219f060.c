// FUN_overlay_20__0219f060 - readable. matched: src/ov020/FUN_overlay_20__0219f060.c
/* Initialize static fixed-point parameters and spline waypoints for swoop dive. */
#define OV_SELF_0219F060
#include "psz_ov020.h"

void BossReyburn_StaticInitDiveParams(void)
{
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB14, 30720);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB08, 61440);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParams, 90112);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB10, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB04, 180224);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB38, 410);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB34, 4096);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB30, 410);
    vec3_set(&g_BossReyburn_DivePt0, 0,4096,-8192);
    vec3_set(&g_BossReyburn_DivePt1, 0,0,90112);
    vec3_set(&g_BossReyburn_DivePt2, 0,4096,81920);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB28, 205);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB24, 205);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB20, 122880);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB1C, 40960);
    Upper4_StaticFxParam_Init(g_BossReyburn_DiveParam_FB18, 40960);
}
