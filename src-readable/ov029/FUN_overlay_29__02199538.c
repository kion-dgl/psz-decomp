// FUN_overlay_29__02199538 - readable. matched: src/ov029/FUN_overlay_29__02199538.c
/* Spawn Korse self-destruct explosion effect at joint 0. */
#define OV_SELF_02199538
#include "psz_ov029.h"

void EnemyArca_KorseSpawnBlastFx(EnemyArcaKorseActor *actor)
{
    struct {
        EnemyArcaVec3 copy;
        EnemyArcaVec3 position;
        EnemyArcaMtx33 matrix33;
        EnemyArcaMtx43 matrix43;
        EnemyArcaProjDesc desc;
    } frame;
    void *model_slot = G9Actor_GetModelSlot(actor, 0);

    if (model_slot && G10_ModelGetJointTransform(model_slot, 0, &frame.matrix43, &frame.matrix33)) {
        FbMem_ZeroBytes(&frame.position, 12u);
        NITRO_V4_MtxMultVec43(&frame.position, &frame.matrix43, &frame.position);
        vec3_copy(&frame.copy, &frame.position);
        G10_ProjDescInit(&frame.desc);
        frame.desc.effect_id = 40;
        frame.desc.owner_id = actor->actor_id;
        frame.desc.pos = frame.copy;
        G10_ProjSpawnObject(&frame.desc, 0, 0);
    }
}
