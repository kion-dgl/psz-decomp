// FUN_overlay_28__0219ad48 - readable. matched: src/ov028/FUN_overlay_28__0219ad48.c
/* Spawn Izmaela's joint 0 burst visual effect (VFX 38). */
#define OV_SELF_0219AD48
#include "psz_ov028.h"

void EnemyParu_IzmaelaSpawnBurstFx(EnemyParuIzmaelaActor *actor)
{
    EnemyParuEffectDesc fx_desc;
    EnemyParuMtx43 bone_mtx;
    EnemyParuMtx33 rot_mtx;
    EnemyParuVec3 bone_origin, world_pos;
    void *model_slot = G9Actor_GetModelSlot(actor, 0);

    if (model_slot && G10_ModelGetJointTransform(model_slot, 0, &bone_mtx, &rot_mtx)) {
        int slot_idx;
        FbMem_ZeroBytes(&bone_origin, 12);
        NITRO_V4_MtxMultVec43(&bone_origin, &bone_mtx, &bone_origin);
        vec3_copy(&world_pos, &bone_origin);
        fx_desc.res_id0 = 0xffff;
        fx_desc.res_id1 = 0xffff;
        for (slot_idx = 0; slot_idx < 5; slot_idx++)
            fx_desc.res_slots[slot_idx] = 0xffff;
        fx_desc.param_10 = ENEMY_PARU_HANDLE_NONE;
        fx_desc.param_14 = ENEMY_PARU_HANDLE_NONE;
        fx_desc.speed = ENEMY_PARU_FX_ONE;
        fx_desc.flags = 0;
        vec3_set(&fx_desc.pos, 0, 0, 0);
        vec3_set(&fx_desc.scale, ENEMY_PARU_FX_ONE, ENEMY_PARU_FX_ONE, ENEMY_PARU_FX_ONE);
        fx_desc.rot_x = 0;
        fx_desc.rot_y = 0;
        fx_desc.rot_z = 0;
        fx_desc.rot_pad = 0;
        fx_desc.param_40 = ENEMY_PARU_HANDLE_NONE;
        fx_desc.param_44 = ENEMY_PARU_HANDLE_NONE;
        fx_desc.param_48 = ENEMY_PARU_HANDLE_NONE;
        fx_desc.param_4c = ENEMY_PARU_HANDLE_NONE;
        fx_desc.subtype = 0;
        fx_desc.flags |= 2;
        fx_desc.effect_id = ENEMY_PARU_VFX_DEFAULT_KIND;
        fx_desc.owner_id = ENEMY_PARU_HANDLE_NONE;
        fx_desc.param_5c = 0;
        fx_desc.param_60 = 0;
        fx_desc.effect_id = ENEMY_PARU_VFX_IZMAELA_BURST;
        fx_desc.owner_id = actor->actor_id;
        fx_desc.pos = world_pos;
        G10_ProjSpawnObject(&fx_desc, 0, 0);
    }
}
