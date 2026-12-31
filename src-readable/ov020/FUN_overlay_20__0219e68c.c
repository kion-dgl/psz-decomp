// FUN_overlay_20__0219e68c - readable. matched: src/ov020/FUN_overlay_20__0219e68c.c
/* Advance the shockwave attack collider lifecycle and release handles on completion. */
#define OV_SELF_0219E68C
#include "psz_ov020.h"

void BossReyburn_ShockwaveCtrlUpdate(char *actor_bytes)
{
    char *wave_state = OV_PTR(char *, OV_VPTR_AT(actor_bytes, 228));
    int active_flag = !(OV_S32_AT(wave_state, 28) == -1);
    if (OV020_IS_NONZERO(active_flag)) {
        int step_delta = G8EnemyActor_GetSpeed(actor_bytes);
        switch (OV_S32_AT(wave_state, 28)) {
        case 0: {
            int next_val = OV_S32(OV_U32(OV_S32_AT(wave_state, 16)) + OV_U32(OV020_VOL_S32_AT(g_BossReyburn_ShockwaveParams, 0)));
            char *effect_obj;
            active_flag = !(next_val < OV020_VOL_S32(g_BossReyburn_ZeroFx));
            if (OV020_IS_NONZERO(active_flag)) {
                next_val = OV020_VOL_S32(g_BossReyburn_ZeroFx);
                OV_S32_AT(wave_state, 0) = EffectPool_AllocSlot(actor_bytes, 6, 0, 0);
                ColliderPool_SetSlotPos(actor_bytes, OV_S32_AT(wave_state, 0), OV020_PTR_CONST_VEC3(wave_state + 12));
                ColliderPool_SetSlotYaw(actor_bytes, OV_S32_AT(wave_state, 0), OV_U16_AT(wave_state, 24));
                OV_S32_AT(wave_state, 28) = 1;
            }
            OV_S32_AT(wave_state, 16) = next_val;
            effect_obj = OV_CPTR(HandleTable_ResolveObject(actor_bytes, OV_S32_AT(wave_state, 4)));
            if (effect_obj)
                OV020_VEC3_AT(effect_obj, 92) = OV020_VEC3_AT(wave_state, 12);
            break;
        }
        case 1: {
            int timer = OV_S32(OV_U32(OV_S32_AT(wave_state, 8)) + OV_U32(step_delta));
            OV_S32_AT(wave_state, 8) = timer;
            active_flag = !(timer < OV020_VOL_S32_AT(g_BossReyburn_ShockwaveParams, 3));
            if (active_flag == 0) {
                active_flag = !((OV_U32_AT(OV_VPTR_AT(actor_bytes, 16), 44) & 2) == 0);
                if (active_flag == 0)
                    break;
            }
            ColliderPool_ReleaseSlot(actor_bytes, OV_S32_AT(wave_state, 0));
            OV_S32_AT(wave_state, 0) = g_BossReyburn_InvalidHandleB;
            OV_S32_AT(wave_state, 28) = 2;
            break;
        }
        case 2: {
            int next_val = OV_S32(OV_U32(OV_S32_AT(wave_state, 16)) - OV_U32(OV020_VOL_S32_AT(g_BossReyburn_ShockwaveParams, 0)));
            active_flag = !(next_val > OV020_VOL_S32_AT(g_BossReyburn_ShockwaveParams, 1));
            if (OV020_IS_NONZERO(active_flag)) {
                FieldHandleTable_ReleaseEntry(actor_bytes, OV_S32_AT(wave_state, 4));
                BossReyburn_ShockwaveCtrlReset(wave_state);
            } else {
                char *effect_obj;
                OV_S32_AT(wave_state, 16) = next_val;
                effect_obj = OV_CPTR(HandleTable_ResolveObject(actor_bytes, OV_S32_AT(wave_state, 4)));
                if (effect_obj)
                    OV020_VEC3_AT(effect_obj, 92) = OV020_VEC3_AT(wave_state, 12);
            }
            break;
        }
        }
    }
}
