// FUN_overlay_31__0219c32c - readable. matched: src/ov031/FUN_overlay_31__0219c32c.c
/* Construct a ground impact blast hazard effect at the meteor impact point. */
#define OV_SELF_0219C32C
#include "psz_ov031.h"

void *BossMother_BlastFxCtor(int *fx, void *position, int *owner_id)
{
    int req[25];
    void *res;

    FieldEnemy_InitBase(fx);
    fx[0] = OV031_PTR_U32(g_BossMother_BlastFxVtable);
    fx[87] = 0;
    res = EnemyResourceCache_GetSubResource(g_BossMother_EnemyResCache, BOSS_MOTHER_RES_CORE, 5);
    G10_ProjDescInit(req);
    req[22] = *owner_id;
    OV_PTR_AT(BossMotherVec3, req, 8 * 4) = *OV_PTR(BossMotherVec3 *, position);
    EffectNode_CopyHeader(req, res);
    req[7] &= ~2;
    req[7] |= 0x4000;
    BossMother_BlastFxSetup(fx, req);
    return fx;
}
