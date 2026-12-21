// FUN_overlay_31__0219bffc - readable. matched: src/ov031/FUN_overlay_31__0219bffc.c
/* Construct a meteor target reticle effect tracking a player with timed launch delay. */
#define OV_SELF_0219BFFC
#include "psz_ov031.h"

void *BossMother_ReticleFxCtor(int *fx, int owner_ptr, void *position, int *owner_id, int *player_slot, int delay)
{
    int req[25], neg_delay;
    unsigned int float_bits;
    void *res;

    FieldEnemy_InitBase(fx);
    fx[0] = OV031_PTR_U32(g_BossMother_ReticleFxVtable);
    fx[65] = owner_ptr;
    fx[66] = *player_slot;
    fx[67] = 0;
    neg_delay = OV_S32(0u - OV_U32(delay));
    if (neg_delay > 0)
        float_bits = SoftFloat_Mul(BOSS_MOTHER_HALF_FLOAT_BITS, SoftFloat_FromInt(OV_U32(neg_delay) << 12));
    else
        float_bits = SoftFloat_Div(SoftFloat_FromInt(OV_U32(neg_delay) << 12), BOSS_MOTHER_HALF_FLOAT_BITS);
    fx[37] = SoftFloat_ToInt(float_bits);
    res = EnemyResourceCache_GetSubResource(g_BossMother_EnemyResCache, BOSS_MOTHER_RES_CORE, 3);
    G10_ProjDescInit(req);
    req[22] = *owner_id;
    OV_PTR_AT(BossMotherVec3, req, 8 * 4) = *OV_PTR(BossMotherVec3 *, position);
    EffectNode_CopyHeader(req, res);
    req[5] = 80;
    BossMother_ReticleFxSetup(fx, req);
    return fx;
}
