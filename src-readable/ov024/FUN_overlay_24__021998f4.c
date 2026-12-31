// FUN_overlay_24__021998f4 - readable. matched: src/ov024/FUN_overlay_24__021998f4.c
/* Enter Lion idle state: start idle animation, step back, and cache forward walk-in step. */
#define OV_SELF_021998F4
#include "psz_ov024.h"

void EnemyGurhacia_LionIdleState_Enter(EnemyGurhaciaLionIdleState *state)
{
    struct {
        int back_scale;
        int fwd_scale;
        EnemyGurhaciaVec3 forward;
        EnemyGurhaciaVec3 backward;
    } frame;
    EnemyGurhaciaLionActor *actor;
    int frame_dt, step_speed;
    unsigned short yaw;
    short *sincos_tbl = g_EnemyGurhacia_SinCosTable;
    unsigned int tbl_idx;

    StageEvent_StartTrack(state->actor, 0, 0, ENEMY_GURHACIA_FX_ONE, 0);
    ColliderList_SetSlotActive(state->actor, 0, 0);
    actor = OV_PTR(EnemyGurhaciaLionActor *, state->actor);
    frame_dt = G8EnemyActor_GetSpeed(actor);
    yaw = actor->yaw;
    step_speed = AT1_FX_Div(12288, AT1_FX_Div(122880, frame_dt));
    tbl_idx = OV_U32(OV024_SINCOS_IDX(yaw));
    frame.forward.x = sincos_tbl[tbl_idx];
    frame.forward.y = 0;
    frame.forward.z = sincos_tbl[tbl_idx + 1];
    state->forward_step = frame.forward;
    frame.fwd_scale = step_speed;
    CurveSpline_ScaleVec3InPlace(&state->forward_step, &frame.fwd_scale);
    state->step_count = AT1_FX_Div(122880, frame_dt) >> 12;
    tbl_idx = OV_U32(OV024_SINCOS_IDX(OV_U16(yaw + ENEMY_GURHACIA_ANGLE_HALF)));
    frame.backward.x = sincos_tbl[tbl_idx];
    frame.backward.y = 0;
    frame.backward.z = sincos_tbl[tbl_idx + 1];
    frame.back_scale = 12288;
    CurveSpline_ScaleVec3InPlace(&frame.backward, &frame.back_scale);
    EnemyGurhacia_LionActor_AddPositionDelta(state->actor, &frame.backward);
}
