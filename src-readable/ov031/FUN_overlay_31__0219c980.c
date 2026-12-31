// FUN_overlay_31__0219c980 - readable. matched: src/ov031/FUN_overlay_31__0219c980.c
/* Static initializer for Mother Core positions, speeds, and Trinity combo orb anchors. */
#define OV_SELF_0219C980
#include "psz_ov031.h"

void BossMother_StaticInitCoreParams(void)
{
    BossMotherVec3 pair_a, pair_b, tri_a, tri_b, tri_c;

    vec3_set(&g_BossMother_CoreStartPos, 0, -3932, -73728);
    vec3_set(&g_BossMother_CorePhase2Pos, 0, -3932, -32851);
    vec3_set(&g_BossMother_CoreForwardPos, 0, -3932, -49235);
    Upper4_StaticFxParam_Init(&g_BossMother_CoreDescentSteps, 49152);
    vec3_set(&g_BossMother_ArenaCenterPos, 0, 0, -49152);
    Upper4_StaticFxParam_Init(&g_BossMother_CoreMoveSpeed, 1229);
    Upper4_StaticFxParam_Init(&g_BossMother_MeteorSpreadRadius, 45056);
    Upper4_StaticFxParam_Init(&g_BossMother_MeteorDropSpeed, 10240);
    Upper4_StaticFxParam_Init(&g_BossMother_CorePhase2Stagger, 2089);
    vec3_set(&pair_a, -12288, BOSS_MOTHER_FX_ONE, -53248);
    BossMother_Vec3CopyRet(&g_BossMother_ComboPairPos0, &pair_a);
    vec3_set(&pair_b, 12288, BOSS_MOTHER_FX_ONE, -53248);
    BossMother_Vec3CopyRet(&g_BossMother_ComboPairPos1, &pair_b);
    vec3_set(&tri_a, -24576, BOSS_MOTHER_FX_ONE, -53248);
    BossMother_Vec3CopyRet(&g_BossMother_ComboTriplePos0, &tri_a);
    vec3_set(&tri_b, 0, BOSS_MOTHER_FX_ONE, -53248);
    BossMother_Vec3CopyRet(&g_BossMother_ComboTriplePos1, &tri_b);
    vec3_set(&tri_c, 24576, BOSS_MOTHER_FX_ONE, -53248);
    BossMother_Vec3CopyRet(&g_BossMother_ComboTriplePos2, &tri_c);
}
