// FUN_overlay_28__0219af98 - readable. matched: src/ov028/FUN_overlay_28__0219af98.c
/* Replace Izmaela's flying orb effect with its detonation blast effect. */
#define OV_SELF_0219AF98
#include "psz_ov028.h"

void EnemyParu_IzmaelaDetonateOrb(EnemyParuIzmaelaActor *actor)
{
    struct {
        EnemyParuVec3 blast_scale;
        EnemyParuVec3 blast_pos;
    } work;
    EnemyParuEffectObj *fx_obj;
    EnemyParuIzmaelaAi *ai;

    EnemyParu_IzmaelaReleaseBlastFx(actor);
    ai = OV_PTR(EnemyParuIzmaelaAi *, actor->ai_ctrl);
    if (ai->orb_armed) {
        fx_obj = OV_PTR(EnemyParuEffectObj *, HandleTable_ResolveObject(actor, actor->orb_fx_handle));
        if (fx_obj) {
            work.blast_pos = fx_obj->pos;
            work.blast_scale.x = ENEMY_PARU_FX_ONE;
            work.blast_scale.y = ENEMY_PARU_FX_ONE;
            work.blast_scale.z = ENEMY_PARU_FX_ONE;
            EnemyParu_IzmaelaReleaseOrbFx(actor);
            actor->blast_fx_handle = FieldPropMgr_SpawnActor(actor, 2, 0, 0);
            fx_obj = OV_PTR(EnemyParuEffectObj *, HandleTable_ResolveObject(actor, actor->blast_fx_handle));
            if (fx_obj) {
                fx_obj->pos = work.blast_pos;
                fx_obj->scale = work.blast_scale;
                OV028_VOLATILE_S32(fx_obj->flags) |= 0x4000;
                OV028_VOLATILE_S32(fx_obj->flags) |= 0x8000;
                OV028_VOLATILE_S32(fx_obj->flags) |= 0x10000;
                OV028_VOLATILE_S32(fx_obj->flags) |= 0x20000;
            }
        }
    }
}
