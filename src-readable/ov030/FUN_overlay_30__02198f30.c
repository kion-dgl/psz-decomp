// FUN_overlay_30__02198f30 - readable. matched: src/ov030/FUN_overlay_30__02198f30.c
/* Spawn Eulad's ranged projectile scaled by stage difficulty and extend its lifetime by 1.5x. */
#define OV_SELF_02198F30
#include "psz_ov030.h"

void EnemyShrine_EuladSpawnProjectile(EnemyShrineActor *actor)
{
    EnemyShrineVec3 spawn_pos = actor->pos;
    int difficulty;
    EnemyShrineProjDesc desc;
    int slot_idx, start_time, span;
    EnemyShrineProjEffect *proj_fx;

    desc.slot_ids[0] = 65535;
    desc.slot_ids[1] = 65535;
    for (slot_idx = 0; slot_idx < 5; slot_idx++)
        desc.slot_ids[slot_idx + 2] = 65535;
    desc.param_a = ENEMY_SHRINE_HANDLE_NONE;
    desc.param_b = ENEMY_SHRINE_HANDLE_NONE;
    desc.speed_scale = ENEMY_SHRINE_FX_ONE;
    desc.flags = 0;
    vec3_set(&desc.pos, 0, 0, 0);
    vec3_set(&desc.scale, ENEMY_SHRINE_FX_ONE, ENEMY_SHRINE_FX_ONE, ENEMY_SHRINE_FX_ONE);
    desc.rot[0] = 0;
    desc.rot[1] = 0;
    desc.rot[2] = 0;
    desc.rot[3] = 0;
    desc.extra_a = ENEMY_SHRINE_HANDLE_NONE;
    desc.extra_b = ENEMY_SHRINE_HANDLE_NONE;
    desc.extra_c = ENEMY_SHRINE_HANDLE_NONE;
    desc.extra_d = ENEMY_SHRINE_HANDLE_NONE;
    desc.extra_flags = 0;
    desc.flags |= 2u;
    desc.proj_kind = 149;
    desc.owner_id = ENEMY_SHRINE_HANDLE_NONE;
    desc.user_a = 0;
    desc.user_b = 0;
    desc.owner_id = actor->actor_id;
    desc.pos = spawn_pos;
    desc.rot[1] = actor->yaw;
    difficulty = g_EnemyShrine_DifficultyState[13];
    desc.user_b = 0;
    if (difficulty == 2)
        desc.proj_kind = 24;
    else
        desc.proj_kind = 16;
    proj_fx = OV_PTR(EnemyShrineProjEffect *, G10_ProjSpawnObject(&desc, difficulty + 1, 0));
    if (proj_fx) {
        start_time = proj_fx->start_time;
        span = OV_S32(OV_U32(proj_fx->end_time) - OV_U32(start_time));
        proj_fx->end_time = OV_S32(OV_U32(start_time) + OV_U32(OV030_FX_MUL_I(span, 6144)));
    }
}
