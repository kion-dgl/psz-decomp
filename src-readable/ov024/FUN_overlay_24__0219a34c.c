// FUN_overlay_24__0219a34c - readable. matched: src/ov024/FUN_overlay_24__0219a34c.c
/* Spawn the Lizard's spit projectile at its position and double the spawned projectile's span. */
#define OV_SELF_0219A34C
#include "psz_ov024.h"

void EnemyGurhacia_LizardActor_SpawnSpitProj(EnemyGurhaciaActorCommon *actor)
{
    EnemyGurhaciaVec3 origin = actor->pos;
    int spawn_mode;
    unsigned short yaw = actor->yaw;
    char *bone_entry, *proj_obj;
    EnemyGurhaciaProjDesc desc;
    int idx, base_val, span;

    spawn_mode = 0;
    bone_entry = EffectPool_FindBone(actor, 1);
    if (bone_entry)
        spawn_mode = OV_S8_AT(bone_entry, 13);
    desc.ids[0] = 65535u;
    desc.ids[1] = 65535u;
    for (idx = 0; idx < 5; idx++)
        desc.ids[idx + 2] = 65535u;
    desc.a16 = ENEMY_GURHACIA_HANDLE_NONE;
    desc.a20 = ENEMY_GURHACIA_HANDLE_NONE;
    desc.rate = ENEMY_GURHACIA_FX_ONE;
    desc.flags = 0;
    vec3_set(&desc.position, 0, 0, 0);
    vec3_set(&desc.scale, ENEMY_GURHACIA_FX_ONE, ENEMY_GURHACIA_FX_ONE, ENEMY_GURHACIA_FX_ONE);
    desc.rotation[0] = 0;
    desc.rotation[1] = 0;
    desc.rotation[2] = 0;
    desc.rotation[3] = 0;
    desc.v64 = ENEMY_GURHACIA_HANDLE_NONE;
    desc.v68 = ENEMY_GURHACIA_HANDLE_NONE;
    desc.v72 = ENEMY_GURHACIA_HANDLE_NONE;
    desc.v76 = ENEMY_GURHACIA_HANDLE_NONE;
    desc.v80 = 0;
    desc.flags |= 2u;
    desc.kind = 149;
    desc.owner = ENEMY_GURHACIA_HANDLE_NONE;
    desc.v92 = 0;
    desc.v96 = 0;
    desc.kind = 16;
    desc.owner = actor->actor_id;
    desc.position = origin;
    desc.rotation[1] = OV_S16(yaw);
    desc.v96 = 1;
    proj_obj = G10_ProjSpawnObject(&desc, spawn_mode, 0);
    if (proj_obj) {
        base_val = OV_S32_AT(proj_obj, 0x44);
        span = OV_INT(OV_U32(OV_S32_AT(proj_obj, 0x48)) - OV_U32(base_val));
        OV_U32_AT(proj_obj, 0x48) = OV_U32(base_val) + OV024_FX_MUL_U32(span, 8192);
    }
}
