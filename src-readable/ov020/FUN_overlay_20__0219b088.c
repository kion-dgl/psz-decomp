// FUN_overlay_20__0219b088 - readable. matched: src/ov020/FUN_overlay_20__0219b088.c
/* Accelerate upward and pitch body until reaching sky-orbit altitude. */
#define OV_SELF_0219B088
#include "psz_ov020.h"

void BossReyburn_TakeoffUpdateClimbOut(unsigned char *state_bytes)
{
    unsigned char *actor_bytes = OV_PTR(unsigned char *, OV_VPTR_AT(state_bytes, 4));
    BossReyburnVec3 cur_pos = OV020_CONST_VEC3_AT(actor_bytes, 56);
    int reached_alt = !(cur_pos.y > OV020_VOL_S32_AT(g_BossReyburn_TakeoffParams, 6));

    if (OV020_IS_NONZERO(reached_alt)) {
        ModelPartList_SetPartRotX(actor_bytes, 0, 0);
        BossReyburn_FlightResetState(actor_bytes);
        StageStateMachine_QueueDefault(OV_VPTR_AT(state_bytes, 8));
    } else {
        BossReyburnVec3 total_disp, vert_disp, horiz_disp;
        int step_dt, rise_dy, clamped_flag;
        int vel_x, vel_y, vel_z;

        OV_S32_AT(state_bytes, 36) += OV020_VOL_S32_AT(g_BossReyburn_TakeoffParams, 7);
        clamped_flag = !(OV_S32_AT(state_bytes, 36) <= OV020_VOL_S32_AT(g_BossReyburn_TakeoffParams, 4));
        if (OV020_IS_NONZERO(clamped_flag))
            OV_S32_AT(state_bytes, 36) = OV020_VOL_S32_AT(g_BossReyburn_TakeoffParams, 4);

        step_dt = G8EnemyActor_GetSpeed(actor_bytes);
        Fx32_MulToDst(&rise_dy, OV_PTR(const int *, state_bytes + 36), &step_dt);

        vel_x = OV020_FX_MUL_ROUND(OV_S32_AT(state_bytes, 24), step_dt);
        vel_y = OV020_FX_MUL_ROUND(OV_S32_AT(state_bytes, 28), step_dt);
        vel_z = OV020_FX_MUL_ROUND(OV_S32_AT(state_bytes, 32), step_dt);
        vec3_set(&horiz_disp, vel_x, vel_y, vel_z);

        vert_disp.x = 0;
        vert_disp.y = -rise_dy;
        vert_disp.z = 0;
        G10_Vec3Add(&total_disp, &vert_disp, &horiz_disp);
        BossReyburn_FlightSetVelocity(actor_bytes, &total_disp);

        OV_U16_AT(state_bytes, 40) += 18;
        if (OV_U16_AT(state_bytes, 40) > 182)
            OV_U16_AT(state_bytes, 40) = 182;
        OV_U16_AT(state_bytes, 42) += OV_U16_AT(state_bytes, 40);
        BossReyburn_FlightSetPitchBias(actor_bytes, OV_U16_AT(state_bytes, 42));
    }
}
