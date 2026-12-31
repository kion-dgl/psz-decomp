// FUN_overlay_19__0219c470 - readable. matched: src/ov019/FUN_overlay_19__0219c470.c
/* Update Dark Falz's aerial swoop: fly curving swoop passes with vertical sine bobbing, trail fx, and phase transitions. */
#define OV_SELF_0219C470
#define OV019_ARM_VEC_NORM
#include "psz_ov019.h"

#ifdef __cplusplus
#pragma block_assign on
#pragma always_inline on

static inline int df_swoop_fx_ne(int lhs, int rhs)
{
    if (lhs != rhs)
        return 1;
    return 0;
}

extern "C" {
void BossDarkFalz_AerialSwoopUpdate(void *state)
{
    void *actor = OV_VPTR_AT(state, 4);
    void *trail_obj;
    BossDarkFalzVec3 fwd_vec1, motion_vec, fwd_vec2, pos_flat, zero_vec, pos_bob, pos_trail, pos_sfx, rot_vec, unit_vec;
    int speed_fx, bob_height, bob_amp, sine_val, dist_sq;

    if (OV_S32_AT(state, 0x1c) > 0 && OV_S32_AT(state, 0x1c) < 3) {
        OV_S32_AT(state, 0x14) += OV_S32_AT(g_BossDarkFalz_SwoopTuning, 0xc);
        OV_S32_AT(state, 0x14) = (OV_S32_AT(state, 0x14) <= 0) ? 0 : OV_S32_AT(state, 0x14);
        OV_S32_AT(state, 0x14) = (OV_S32_AT(state, 0x14) >= DF_FX_ONE) ? DF_FX_ONE : OV_S32_AT(state, 0x14);
        Fx32_MulToDst(&speed_fx, &g_BossDarkFalz_SwoopSpeedFx, OV_OFF_T(int, state, 0x14));
        G8EnemyActor_GetForward(actor, &fwd_vec1);
        motion_vec.x = OV_S32((OV_S64(fwd_vec1.x) * speed_fx + DF_FX_HALF) >> 12);
        motion_vec.y = OV_S32((OV_S64(fwd_vec1.y) * speed_fx + DF_FX_HALF) >> 12);
        motion_vec.z = OV_S32((OV_S64(fwd_vec1.z) * speed_fx + DF_FX_HALF) >> 12);
        BossDarkFalz_ApplyScaledMotion(actor, &motion_vec);
        {
            unsigned short turn_step = g_BossDarkFalz_SwoopTurnAngles[OV_S32_AT(state, 0x20)];
            rot_vec = motion_vec;
            Math_RotateVecY(&rot_vec, turn_step);
            StageActor_SetYawFromVec(actor, &rot_vec);
        }
    } else {
        G8EnemyActor_GetForward(actor, &fwd_vec2);
        pos_flat = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
        pos_flat.y = 0;
        dist_sq = OV_S32((OV_S64(pos_flat.z) * pos_flat.z + DF_FX_HALF) >> 12) +
                  (OV_S32((OV_S64(pos_flat.x) * pos_flat.x + DF_FX_HALF) >> 12) +
                   OV_S32((OV_S64(pos_flat.y) * pos_flat.y + DF_FX_HALF) >> 12));
        if (df_swoop_fx_ne(dist_sq, g_BossDarkFalz_ZeroFx)) {
            unit_vec = pos_flat;
            if (unit_vec.x || unit_vec.y || unit_vec.z)
                StageVec3_NormalizeHw(&unit_vec, &unit_vec);
            Math_RotateVecY(&pos_flat, DF_YAW_HALF_TURN);
            zero_vec.x = 0;
            zero_vec.y = 0;
            zero_vec.z = 0;
            StageActor_ClampTurnDirV5(actor, &zero_vec, &fwd_vec2, &pos_flat, 0x520);
            StageActor_SetYawFromVec(actor, &zero_vec);
        }
    }
    sine_val = g_BossDarkFalz_SinCosTable[(OV_U16_AT(state, 0x18) >> 4) * 2];
    Fx32_MulToDst(&bob_amp, &sine_val, &g_BossDarkFalz_SwoopBobScale);
    Fx32_MulToDst(&bob_height, &bob_amp, OV_OFF_T(int, state, 0x10));
    {
        int next_y = OV_S32_AT(state, 0xc) + bob_height;
        OV_U16_AT(state, 0x18) += 0x500;
        pos_bob = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
        pos_bob.y = next_y;
        OV_PTR_AT(BossDarkFalzVec3, actor, 0x38) = pos_bob;
    }
    if (OV_S32_AT(state, 0x1c) == 3)
        Fx32_MulInPlace(OV_OFF_T(int, state, 0x10), &g_BossDarkFalz_SwoopBobDamp);
    if (BossDarkFalz_ConsumeSwoopTrailFlags(actor) == 1 && BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
        pos_trail = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
        trail_obj = psz_new(0x34);
        if (trail_obj)
            trail_obj = BossDarkFalz_TrailFxCtor(trail_obj, &pos_trail);
        BossDarkFalz_AddSubObj(actor, trail_obj);
    }
    if (StageEvent_IsTrackEnding(actor, 0)) {
        OV_S32_AT(state, 0x1c)++;
        if (OV_S32_AT(state, 0x1c) >= 4)
            StageStateMachine_QueueDefault(OV_VPTR_AT(state, 8));
        else if (OV_S32_AT(state, 0x1c) == 3)
            StageEvent_StartTrack(actor, 0, 5, DF_FX_ONE, 0);
        else if (OV_S32_AT(state, 0x1c) == 1) {
            if (!StageActor_RandRange(actor, 4))
                StageEvent_StartTrack(actor, 0, 8, DF_FX_ONE, 0);
            else
                StageEvent_StartTrack(actor, 0, 4, DF_FX_ONE, 0);
        } else {
            if (!StageActor_RandRange(actor, 2))
                StageEvent_StartTrack(actor, 0, 8, DF_FX_ONE, 0);
            else
                StageEvent_StartTrack(actor, 0, 4, DF_FX_ONE, 0);
        }
    }
    if (BossDarkFalz_HasAudioTriggerFlag(actor) == 1) {
        pos_sfx = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
        StageAudio_PlaySfxAtPos(actor, 0x1d, 12, &pos_sfx, 1);
    }
}
}
#endif
