// FUN_overlay_31__0219b6bc - readable. matched: src/ov031/FUN_overlay_31__0219b6bc.c
/* Compute Mother Core's yaw toward its current target, clamped to +/-6144 angle units. */
#define OV_SELF_0219B6BC
#include "psz_ov031.h"

unsigned short BossMother_CoreCalcClampedYaw(BossMotherCoreActor *core)
{
    void *ai = core->ai_ctrl;
    BossMotherVec3 target_pos = g_BossMother_ZeroVec3;
    BossMotherVec3 delta;
    unsigned short angle;
    int is_neg;

    BossMother_CoreAiGetTargetPos(ai, &target_pos);
    G10_Vec3Sub(&delta, &target_pos, &g_BossMother_CoreForwardPos);
    angle = AT1_FX_Atan2Idx(delta.x, delta.z);
    is_neg = 0;
    if (angle >= BOSS_MOTHER_ANGLE_HALF) {
        angle = OV_U16(BOSS_MOTHER_ANGLE_FULL - angle);
        is_neg = 1;
    }
    if (angle > 6144)
        angle = 6144;
    if (is_neg == 1)
        angle = OV_U16(BOSS_MOTHER_ANGLE_FULL - angle);
    return angle;
}
