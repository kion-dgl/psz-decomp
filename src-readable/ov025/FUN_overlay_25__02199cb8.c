// FUN_overlay_25__02199cb8 - readable. matched: src/ov025/FUN_overlay_25__02199cb8.c
/* Update the Frog spit projectile trajectory, check collider hits, and transition to ground splash on landing. */
#define OV_SELF_02199CB8
#include "psz_ov025.h"

void EnemyOzette_FrogUpdateSpit(EnemyOzetteFrogActor *actor)
{
    EnemyOzetteEffectObj *effect;
    EnemyOzetteVec3 splash_dir;
    unsigned short splash_yaw;

    if (actor->spit_state == 1) {
        actor->spit_fx_vel.y -= g_EnemyOzette_FrogHopStartFrame[1];
        G10_Vec3AddInPlace(&actor->spit_col_pos, &actor->spit_col_vel);
        G10_Vec3AddInPlace(&actor->spit_fx_pos, &actor->spit_fx_vel);
        effect = OV_PTR(EnemyOzetteEffectObj *, HandleTable_ResolveObject(actor, actor->spit_fx_handle));
        if (effect)
            effect->pos = actor->spit_fx_pos;
        ColliderPool_SetSlotPos(actor, actor->spit_collider_handle, &actor->spit_col_pos);
        if (ColliderPool_GetSlotState(actor, actor->spit_collider_handle) > 0) {
            FieldHandleTable_ReleaseEntry(actor, actor->spit_fx_handle);
            actor->spit_fx_handle = ENEMY_OZETTE_HANDLE_NONE;
            ColliderPool_ReleaseSlot(actor, actor->spit_collider_handle);
            actor->spit_collider_handle = ENEMY_OZETTE_HANDLE_NONE;
            actor->spit_state = 0;
        } else if (actor->spit_fx_pos.y < 0) {
            ColliderPool_ReleaseSlot(actor, actor->spit_collider_handle);
            actor->spit_collider_handle = ENEMY_OZETTE_HANDLE_NONE;
            FieldHandleTable_ReleaseEntry(actor, actor->spit_fx_handle);
            actor->spit_fx_handle = ENEMY_OZETTE_HANDLE_NONE;
            actor->spit_fx_pos.y = 0;
            splash_dir = actor->spit_fx_vel;
            G8Vec3_NormalizeInPlace(&splash_dir);
            splash_yaw = FX_AcosIdx(splash_dir.x);
            actor->spit_fx_handle = FieldPropMgr_SpawnActor(actor, 3, 0, 0);
            effect = OV_PTR(EnemyOzetteEffectObj *, HandleTable_ResolveObject(actor, actor->spit_fx_handle));
            if (effect) {
                effect->pos = actor->spit_fx_pos;
                effect->flags |= 0x4000u;
                effect->yaw = splash_yaw;
                EffectNode_RefreshTransform(effect);
            }
            actor->spit_state = 2;
        }
    } else if (actor->spit_state == 2 && HandleTable_IsEmpty(actor)) {
        FieldHandleTable_ReleaseEntry(actor, actor->spit_fx_handle);
        actor->spit_fx_handle = ENEMY_OZETTE_HANDLE_NONE;
        actor->spit_state = 0;
    }
}
