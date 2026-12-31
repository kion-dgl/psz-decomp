// FUN_overlay_19__02198814 - readable. matched: src/ov019/FUN_overlay_19__02198814.c
/* Turn Dark Falz toward a target direction and advance forward along the resulting heading. */
#define OV_SELF_02198814
#include "psz_ov019.h"

void BossDarkFalz_TurnAndMoveTowardDir(char *actor, const BossDarkFalzVec3 *target_dir)
{
    BossDarkFalzVec3 next_dir, cur_forward;
    int turn_scaled, move_speed, turn_accel;
    unsigned short max_turn;

    next_dir.x = 0;
    next_dir.y = 0;
    next_dir.z = 0;
    G8EnemyActor_GetForward(actor, &cur_forward);
    turn_scaled = OV_U32(OV_S32_AT(actor, 0x198)) * 192;
    max_turn = turn_scaled / DF_FX_ONE;
    StageActor_ClampTurnDirV5(actor, &next_dir, &cur_forward, target_dir, max_turn);
    StageActor_SetYawFromVec(actor, &next_dir);
    if (next_dir.x || next_dir.y || next_dir.z)
        StageVec3_NormalizeHw(&next_dir, &next_dir);
    turn_accel = OV_S32_AT(actor, 0x198);
    Fx32_MulToDst(&move_speed, &g_BossDarkFalz_MoveSpeedFx, &turn_accel);
    next_dir.x = OV_S32((OV_S64(next_dir.x) * move_speed + DF_FX_HALF) >> 12);
    next_dir.y = OV_S32((OV_S64(next_dir.y) * move_speed + DF_FX_HALF) >> 12);
    next_dir.z = OV_S32((OV_S64(next_dir.z) * move_speed + DF_FX_HALF) >> 12);
    BossDarkFalz_ApplyScaledMotion(actor, &next_dir);
    OV_S32_AT(actor, 0x19c) = 1;
}
