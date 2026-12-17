// FUN_overlay_26__0219a540 - readable. matched: src/ov026/FUN_overlay_26__0219a540.c
/* Spawn Stagg's kind-18 ice projectile at the actor's world position and scale its lifetime by 1.5x. */
#define OV_SELF_0219A540
#include "psz_ov026.h"

void EnemyRioh_StaggFireIceShot(EnemyRiohBaseActor *actor)
{
    EnemyRiohVec3 position = actor->pos;
    int mode = 0;
    unsigned short angle = actor->yaw;
    EnemyRiohBoneEntry *bone = OV_PTR(EnemyRiohBoneEntry *, EffectPool_FindBone(actor, 1));
    EnemyRiohProjDesc desc;
    int idx = 0;
    int base = 0;
    int delta = 0;
    EnemyRiohProjEffect *effect;

    if (bone)
        mode = bone->mode;
    desc.ids[0] = 65535;
    desc.ids[1] = 65535;
    for (idx = 0; idx < 5; idx++)
        desc.ids[idx + 2] = 65535;
    desc.param_10 = -1;
    desc.param_14 = -1;
    desc.rate = ENEMY_RIOH_FX_ONE;
    desc.flags = 0;
    vec3_set(&desc.position, 0, 0, 0);
    vec3_set(&desc.scale, ENEMY_RIOH_FX_ONE, ENEMY_RIOH_FX_ONE, ENEMY_RIOH_FX_ONE);
    desc.rotation[0] = 0;
    desc.rotation[1] = 0;
    desc.rotation[2] = 0;
    desc.rotation[3] = 0;
    desc.slot_40 = -1;
    desc.slot_44 = -1;
    desc.slot_48 = -1;
    desc.slot_4c = -1;
    desc.slot_50 = 0;
    desc.flags |= 2;
    desc.kind = 149;
    desc.owner_id = -1;
    desc.param_5c = 0;
    desc.param_60 = 0;
    desc.kind = 18;
    desc.owner_id = actor->actor_id;
    desc.position = position;
    desc.rotation[1] = angle;
    desc.param_60 = 1;
    effect = OV_PTR(EnemyRiohProjEffect *, G10_ProjSpawnObject(&desc, mode, 0));
    if (effect) {
        base = effect->lifetime_base;
        delta = OV_S32(effect->lifetime_end - OV_U32(base));
        effect->lifetime_end = OV_U32(base) + OV026_FX_MUL_U(delta, 6144);
    }
}
