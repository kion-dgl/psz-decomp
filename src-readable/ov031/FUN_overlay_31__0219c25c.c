// FUN_overlay_31__0219c25c - readable. matched: src/ov031/FUN_overlay_31__0219c25c.c
/* Construct a falling meteor projectile effect with velocity and lifetime. */
#define OV_SELF_0219C25C
#include "psz_ov031.h"

void *BossMother_MeteorFxCtor(int *fx, void *position, int *velocity, int life, int *owner_id)
{
    int req[25];
    void *res;

    FieldEnemy_InitBase(fx);
    fx[0] = OV031_PTR_U32(g_BossMother_MeteorFxVtable);
    OV_PTR_AT(BossMotherVec3, fx, 65 * 4) = *OV_PTR(BossMotherVec3 *, velocity);
    res = EnemyResourceCache_GetSubResource(g_BossMother_EnemyResCache, BOSS_MOTHER_RES_CORE, 4);
    G10_ProjDescInit(req);
    req[22] = *owner_id;
    OV_PTR_AT(BossMotherVec3, req, 8 * 4) = *OV_PTR(BossMotherVec3 *, position);
    EffectNode_CopyHeader(req, res);
    req[7] |= 0x4000;
    req[5] = life;
    if (velocity[1] > 0)
        OV_PTR(unsigned short *, req)[28] = BOSS_MOTHER_ANGLE_HALF;
    AuraFx_InitFromRequest(fx, req, 0);
    fx[43] = 2;
    return fx;
}
