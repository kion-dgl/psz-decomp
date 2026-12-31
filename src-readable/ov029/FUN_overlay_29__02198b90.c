// FUN_overlay_29__02198b90 - readable. matched: src/ov029/FUN_overlay_29__02198b90.c
/* Spawn a burst projectile effect at Finjer joint 0 and bind it in the handle table. */
#define OV_SELF_02198B90
#include "psz_ov029.h"

void EnemyArca_FinjerSpawnJointFx(EnemyArcaFinjerActor *actor)
{
    struct {
        EnemyArcaVec3 copy;
        EnemyArcaVec3 position;
        EnemyArcaMtx33 matrix33;
        EnemyArcaMtx43 matrix43;
        EnemyArcaProjDesc desc;
    } frame;
    int slot = HandleTable_FindFreeSlot(actor);
    void *model_slot;
    void *effect_obj;

    if (slot == ENEMY_ARCA_HANDLE_NONE)
        return;
    model_slot = G9Actor_GetModelSlot(actor, 0);
    if (model_slot && G10_ModelGetJointTransform(model_slot, 0, &frame.matrix43, &frame.matrix33)) {
        FbMem_ZeroBytes(&frame.position, 12u);
        NITRO_V4_MtxMultVec43(&frame.position, &frame.matrix43, &frame.position);
        vec3_copy(&frame.copy, &frame.position);
        G10_ProjDescInit(&frame.desc);
        frame.desc.effect_id = 38;
        frame.desc.owner_id = actor->actor_id;
        frame.desc.pos = frame.copy;
        effect_obj = G10_ProjSpawnObject(&frame.desc, 0, 0);
        if (effect_obj)
            HandleTable_BindSlot(actor, effect_obj, slot, 0);
    }
}
