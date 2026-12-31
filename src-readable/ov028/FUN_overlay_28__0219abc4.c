// FUN_overlay_28__0219abc4 - readable. matched: src/ov028/FUN_overlay_28__0219abc4.c
/* Advance Izmaela's airborne orb position, gravity velocity, and spin orientation. */
#define OV_SELF_0219ABC4
#include "psz_ov028.h"

void EnemyParu_IzmaelaUpdateOrb(EnemyParuIzmaelaActor *actor)
{
    EnemyParuVec3 orb_pos;
    EnemyParuEffectObj *orb_fx = OV_PTR(EnemyParuEffectObj *, HandleTable_ResolveObject(actor, actor->orb_fx_handle));
    void *blast_fx = HandleTable_ResolveObject(actor, actor->blast_fx_handle);

    if (orb_fx && !blast_fx) {
        int next_vy;

        orb_pos = orb_fx->pos;
        orb_pos.x += actor->orb_vel.x;
        orb_pos.y += actor->orb_vel.y;
        orb_pos.z += actor->orb_vel.z;
        orb_fx->pos = orb_pos;
        next_vy = actor->orb_vel.y + g_EnemyParu_IzmaelaOrbParams[1];
        if (OV028_IS_TRUE(next_vy < g_EnemyParu_IzmaelaOrbParams[3]))
            next_vy = OV028_VOLATILE_S32(g_EnemyParu_IzmaelaOrbParams[3]);
        actor->orb_vel.y = next_vy;
        orb_fx->yaw += 2304;
        EffectNode_RefreshTransform(orb_fx);
        orb_fx->pitch += 4096;
        EffectNode_RefreshTransform(orb_fx);
    }
}
