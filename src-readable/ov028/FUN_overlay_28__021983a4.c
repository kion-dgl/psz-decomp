// FUN_overlay_28__021983a4 - readable. matched: src/ov028/FUN_overlay_28__021983a4.c
/* Tick Pobomma launched bomb through bounce flight, fuse wait, and explosion phases. */
#define OV_SELF_021983A4
#include "psz_ov028.h"

void EnemyParu_PobommaUpdateBomb(EnemyParuPobommaActor *actor)
{
    EnemyParuEffectObj *fx_obj;
    EnemyParuEffectDesc blast_desc;
    short audio_pos[2];

    if (actor->bomb_phase == 1) {
        actor->bomb_fx_vel.y -= g_EnemyParu_PobommaParams[3];
        G10_Vec3AddInPlace(&actor->bomb_col_pos, &actor->bomb_col_vel);
        G10_Vec3AddInPlace(&actor->bomb_fx_pos, &actor->bomb_fx_vel);
        fx_obj = OV_PTR(EnemyParuEffectObj *, HandleTable_ResolveObject(actor, actor->bomb_fx_handle));
        if (fx_obj)
            fx_obj->pos = actor->bomb_fx_pos;
        ColliderPool_SetSlotPos(actor, actor->bomb_col_handle, &actor->bomb_col_pos);
        if (OV028_ENUM_BOOL(actor->bomb_fx_pos.y < g_EnemyParu_PobommaParams[2])) {
            if (actor->bomb_bounces > 2) {
                actor->bomb_fx_pos.y = g_EnemyParu_PobommaParams[2];
                actor->bomb_grounded = 1;
            } else {
                actor->bomb_fx_pos.y = g_EnemyParu_PobommaParams[2];
                actor->bomb_fx_vel.y = -actor->bomb_fx_vel.y;
                G8Vec3_ScaleFixed(&actor->bomb_fx_vel, ENEMY_PARU_FX_HALF);
                G8Vec3_ScaleFixed(&actor->bomb_col_vel, ENEMY_PARU_FX_HALF);
            }
            actor->bomb_bounces++;
        }
        if (ColliderPool_GetSlotState(actor, actor->bomb_col_handle) > 0 || actor->bomb_grounded) {
            ColliderPool_ReleaseSlot(actor, actor->bomb_col_handle);
            actor->bomb_col_handle = ENEMY_PARU_HANDLE_NONE;
            if (actor->bomb_grounded)
                actor->bomb_phase = 2;
            else
                actor->bomb_phase = 3;
            actor->bomb_timer = 0;
        }
    } else if (actor->bomb_phase == 2) {
        if (OV_U32(actor->bomb_timer) >= 30) {
            actor->bomb_phase = 3;
            actor->bomb_timer = 0;
        } else
            actor->bomb_timer++;
    } else if (actor->bomb_phase == 3) {
        FieldHandleTable_ReleaseEntry(actor, actor->bomb_fx_handle);
        actor->bomb_fx_handle = ENEMY_PARU_HANDLE_NONE;
        if (!actor->bomb_timer) {
            int slot_idx;
            if (actor->bomb_grounded) {
                actor->bomb_col_handle = EffectPool_AllocSlot(actor, 1, 0, 0);
                ColliderPool_SetSlotPos(actor, actor->bomb_col_handle, &actor->bomb_col_pos);
            }
            if (OV028_ENUM_BOOL(actor->bomb_fx_pos.y < g_EnemyParu_PobommaParams[1]))
                actor->bomb_fx_pos.y = g_EnemyParu_PobommaParams[1];
            blast_desc.res_id0 = 0xffff;
            blast_desc.res_id1 = 0xffff;
            for (slot_idx = 0; slot_idx < 5; slot_idx++)
                blast_desc.res_slots[slot_idx] = 0xffff;
            blast_desc.param_10 = ENEMY_PARU_HANDLE_NONE;
            blast_desc.param_14 = ENEMY_PARU_HANDLE_NONE;
            blast_desc.speed = ENEMY_PARU_FX_ONE;
            blast_desc.flags = 0;
            vec3_set(&blast_desc.pos, 0, 0, 0);
            vec3_set(&blast_desc.scale, ENEMY_PARU_FX_ONE, ENEMY_PARU_FX_ONE, ENEMY_PARU_FX_ONE);
            blast_desc.rot_x = 0;
            blast_desc.rot_y = 0;
            blast_desc.rot_z = 0;
            blast_desc.rot_pad = 0;
            blast_desc.param_40 = ENEMY_PARU_HANDLE_NONE;
            blast_desc.param_44 = ENEMY_PARU_HANDLE_NONE;
            blast_desc.param_48 = ENEMY_PARU_HANDLE_NONE;
            blast_desc.param_4c = ENEMY_PARU_HANDLE_NONE;
            blast_desc.subtype = 0;
            blast_desc.flags |= 2;
            blast_desc.effect_id = ENEMY_PARU_VFX_DEFAULT_KIND;
            blast_desc.owner_id = ENEMY_PARU_HANDLE_NONE;
            blast_desc.param_5c = 0;
            blast_desc.param_60 = 0;
            blast_desc.pos = actor->bomb_fx_pos;
            blast_desc.flags |= 0x4000;
            blast_desc.owner_id = actor->actor_id;
            blast_desc.effect_id = ENEMY_PARU_VFX_POBOMMA_BLAST;
            G10_ProjSpawnObject(&blast_desc, 0, 0);
            SubHud_CalcSpatialAudio(audio_pos, SubHud_GetGlobalContext(), &actor->bomb_fx_pos, 0);
            StageAudio_PlayCue(4, 0, audio_pos[0], audio_pos[1], ENEMY_PARU_HANDLE_NONE);
        }
        if (OV_U32(actor->bomb_timer) >= 15) {
            if (actor->bomb_col_handle != ENEMY_PARU_HANDLE_NONE) {
                ColliderPool_ReleaseSlot(actor, actor->bomb_col_handle);
                actor->bomb_col_handle = ENEMY_PARU_HANDLE_NONE;
            }
            actor->bomb_phase = 0;
        }
        actor->bomb_timer++;
    }
}
