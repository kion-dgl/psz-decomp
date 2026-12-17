// FUN_overlay_31__02197fdc - readable. matched: src/ov031/FUN_overlay_31__02197fdc.c
/* Construct a phase-2 shatter debris effect projectile with initial velocity. */
#define OV_SELF_02197FDC
#include "psz_ov031.h"

void *BossMother_DebrisFxCtor(int *fx, void *position, void *velocity, int *owner_id)
{
    int req[25];
    void *res;

    FieldEnemy_InitBase(fx);
    fx[0] = OV031_PTR_U32(g_BossMother_DebrisFxVtable);
    OV_PTR_AT(BossMotherVec3, fx, 65 * 4) = *OV_PTR(BossMotherVec3 *, velocity);
    res = EnemyResourceCache_GetSubResource(g_BossMother_EnemyResCache, BOSS_MOTHER_RES_CORE, 2);
    G10_ProjDescInit(req);
    req[22] = *owner_id;
    OV_PTR_AT(BossMotherVec3, req, 8 * 4) = *OV_PTR(BossMotherVec3 *, position);
    EffectNode_CopyHeader(req, res);
    req[5] = 25;
    req[7] |= 0x2000;
    req[7] |= 0x4000;
    req[7] |= 0x8000;
    AuraFx_InitFromRequest(fx, req, 0);
    fx[43] = 2;
    return fx;
}
