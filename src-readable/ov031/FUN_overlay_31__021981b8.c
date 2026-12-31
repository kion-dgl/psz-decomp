// FUN_overlay_31__021981b8 - readable. matched: src/ov031/FUN_overlay_31__021981b8.c
/* Construct a floor pillar hazard effect elevated by the configured height offset. */
#define OV_SELF_021981B8
#include "psz_ov031.h"

void *BossMother_PillarFxCtor(int *fx, BossMotherVec3 *position, int *owner_id, int hit_param)
{
    BossMotherPillarCtorFrame frame;
    void *res;

    FieldEnemy_InitBase(fx);
    fx[0] = OV031_PTR_U32(g_BossMother_PillarFxVtable);
    fx[65] = hit_param;
    fx[88] = 0;
    res = EnemyResourceCache_GetSubResource(g_BossMother_EnemyResCache, BOSS_MOTHER_RES_BLADE, 0);
    frame.spawn_pos = *position;
    frame.spawn_pos.y = position->y + g_BossMother_PillarHeightOff;
    G10_ProjDescInit(frame.request);
    frame.request[22] = *owner_id;
    OV_PTR_AT(BossMotherVec3, frame.request, 8 * 4) = frame.spawn_pos;
    EffectNode_CopyHeader(frame.request, res);
    frame.request[7] |= 0x8000;
    frame.request[7] |= 0x20000;
    frame.request[7] |= 0x10000;
    frame.request[7] &= ~2;
    BossMother_PillarFxSetup(fx, frame.request);
    return fx;
}
