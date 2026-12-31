// FUN_overlay_31__021983b4 - readable. matched: src/ov031/FUN_overlay_31__021983b4.c
/* Construct a blade landing/stagger ring effect at the given world position. */
#define OV_SELF_021983B4
#include "psz_ov031.h"

void *BossMother_RingFxCtor(int *fx, BossMotherVec3 *position, int *owner_id)
{
    int req[25];
    void *res;

    FieldEnemy_InitBase(fx);
    fx[0] = OV031_PTR_U32(g_BossMother_RingFxVtable);
    res = EnemyResourceCache_GetSubResource(g_BossMother_EnemyResCache, BOSS_MOTHER_RES_BLADE, 5);
    G10_ProjDescInit(req);
    req[22] = *owner_id;
    OV_PTR_AT(BossMotherVec3, req, 8 * 4) = *position;
    EffectNode_CopyHeader(req, res);
    req[7] &= ~2;
    req[7] |= 0x10000;
    AuraFx_InitFromRequest(fx, req, 0);
    return fx;
}
