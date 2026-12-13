// FUN_overlay_31__02198440 - readable. matched: src/ov031/FUN_overlay_31__02198440.c
/* Construct a Trinity combo shockwave hazard effect with hit and audio params. */
#define OV_SELF_02198440
#include "psz_ov031.h"

void *BossMother_ShockwaveFxCtor(int *fx, BossMotherVec3 *position, int *owner_id, int hit_param, int sfx_id)
{
    int req[25];
    void *res;

    FieldEnemy_InitBase(fx);
    fx[0] = OV031_PTR_U32(g_BossMother_ShockwaveFxVtable);
    fx[65] = hit_param;
    fx[66] = sfx_id;
    fx[89] = 0;
    res = EnemyResourceCache_GetSubResource(g_BossMother_EnemyResCache, BOSS_MOTHER_RES_BLADE, 3);
    G10_ProjDescInit(req);
    req[22] = *owner_id;
    OV_PTR_AT(BossMotherVec3, req, 8 * 4) = *position;
    EffectNode_CopyHeader(req, res);
    req[7] &= ~2;
    BossMother_ShockwaveFxSetup(fx, req);
    return fx;
}
