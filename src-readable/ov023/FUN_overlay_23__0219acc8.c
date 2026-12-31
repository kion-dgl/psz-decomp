// FUN_overlay_23__0219acc8 - readable. matched: src/ov023/FUN_overlay_23__0219acc8.c
/* Start the Mother warp-blink track and reset warp phase timers. */
#define OV_SELF_0219ACC8
#include "psz_ov023.h"

void EnemyTower_MotherWarpEnter(unsigned int *state_obj)
{
    StageEvent_StartTrack(OV_VPTR(state_obj[1]), 0, 13, ENEMY_TOWER_FX_ONE, 0);
    state_obj[3] = 0;
    state_obj[4] = OV_U32(g_EnemyTower_ZeroFx);
    state_obj[5] = OV_U32(g_EnemyTower_ZeroFx);
}
