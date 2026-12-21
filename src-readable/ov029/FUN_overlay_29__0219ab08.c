// FUN_overlay_29__0219ab08 - readable. matched: src/ov029/FUN_overlay_29__0219ab08.c
/* Spawn Arkzein scaled burst projectile effect at joint 0. */
#define OV_SELF_0219AB08
#include "psz_ov029.h"

void EnemyArca_ArkzeinSpawnBurstFx(EnemyArcaArkzeinActor *actor)
{
    struct {
        EnemyArcaVec3 scale;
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
        frame.copy.y /= 2;
        frame.scale.x = 12288;
        frame.scale.y = 12288;
        frame.scale.z = 12288;
        G10_ProjDescInit(&frame.desc);
        frame.desc.effect_id = 38;
        frame.desc.owner_id = actor->actor_id;
        frame.desc.pos = frame.copy;
        frame.desc.scale = frame.scale;
        G10_ProjSpawnObject(&frame.desc, 0, 0);
    }
}
