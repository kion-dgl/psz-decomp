// FUN_overlay_31__0219b17c - readable. matched: src/ov031/FUN_overlay_31__0219b17c.c
/* Handle Mother Core continuous motion/audio events (descent, forward lunge, return, SFX). */
#define OV_SELF_0219B17C
#include "psz_ov031.h"

void BossMother_CoreHandleMotionEvent(BossMotherCoreActor *core, int event_id)
{
    switch (event_id) {
    case 1: {
        BossMotherVec3 cur_pos = core->pos, span, next_pos;
        int factor, one_fx, step_ratio, speed_dt;

        G10_Vec3Sub(&span, &g_BossMother_CorePhase2Pos, &g_BossMother_CoreStartPos);
        speed_dt = G8EnemyActor_GetSpeed(core);
        one_fx = BOSS_MOTHER_FX_ONE;
        Fx32_DivPtr(&step_ratio, &speed_dt, &g_BossMother_CoreDescentSteps);
        Fx32_MulToDst(&factor, &one_fx, &step_ratio);
        CurveSpline_ScaleVec3InPlace(&span, &factor);
        G10_Vec3Add(&next_pos, &cur_pos, &span);
        core->pos = next_pos;
        break;
    }
    case 12: {
        BossMotherCoreAi *ai = OV_PTR(BossMotherCoreAi *, core->ai_ctrl);
        BossMother_CoreMoveTowardPos(core, &g_BossMother_CoreForwardPos, &g_BossMother_CoreMoveSpeed);
        BossMother_CoreTurnTowardYaw(core, ai->aim_yaw, 1280);
        break;
    }
    case 11:
        BossMother_CoreMoveTowardPos(core, &g_BossMother_CorePhase2Pos, &g_BossMother_CoreMoveSpeed);
        BossMother_CoreTurnTowardYaw(core, 0, 1280);
        break;
    case 3:
        AudioMgr_PlayStreamSlot(BOSS_MOTHER_SFX_BANK, 21, 0, 0, 4);
        break;
    }
}
