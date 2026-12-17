// FUN_overlay_29__0219945c - readable. matched: src/ov029/FUN_overlay_29__0219945c.c
/* Spawn Korse joint 0 muzzle/burst projectile effect. */
#define OV_SELF_0219945C
#include "psz_ov029.h"

void EnemyArca_KorseSpawnJointFx(EnemyArcaKorseActor *actor)
{
    EnemyArcaMtx43 matrix43;
    EnemyArcaMtx33 matrix33;
    EnemyArcaVec3 origin_pos, world_pos;
    EnemyArcaProjDesc desc;
    void *model_slot = G9Actor_GetModelSlot(actor, 0);

    if (model_slot && G10_ModelGetJointTransform(model_slot, 0, &matrix43, &matrix33)) {
        FbMem_ZeroBytes(&origin_pos, 12u);
        NITRO_V4_MtxMultVec43(&origin_pos, &matrix43, &origin_pos);
        vec3_copy(&world_pos, &origin_pos);
        G10_ProjDescInit(&desc);
        desc.effect_id = 38;
        desc.owner_id = actor->actor_id;
        desc.pos = world_pos;
        G10_ProjSpawnObject(&desc, 0, 0);
    }
}
