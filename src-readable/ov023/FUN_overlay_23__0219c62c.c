// FUN_overlay_23__0219c62c - readable. matched: src/ov023/FUN_overlay_23__0219c62c.c
/* Initialize Mother glide-combo velocity, timers, and hover track. */
#define OV_SELF_0219C62C
#define OV023_CUSTOM_ZERO_FX
#define OV023_ZERO_FX_BOX
#define OV023_CUSTOM_GLIDE_PARAMS
#define OV023_GLIDE_PARAMS_BOX
#include "psz_ov023.h"

void EnemyTower_MotherGlideEnter(int *state_obj)
{
    void *actor_obj = OV_VPTR(state_obj[1]);

    if (StageEventCtrl_GetTrackId(actor_obj, 0) != 1)
        StageEvent_StartTrack(actor_obj, 0, 1, ENEMY_TOWER_FX_ONE, 0);
    *OV_PTR(EnemyTowerVec3 *, state_obj + 3) = g_EnemyTower_ZeroVec3;
    {
        int *glide_cfg = g_EnemyTower_MotherGlideParams.slots;
        int *zero_ptr = &g_EnemyTower_ZeroFx.v;
        state_obj[6] = *zero_ptr;
        state_obj[7] = *zero_ptr;
        state_obj[8] = glide_cfg[1];
        state_obj[12] = 0;
        state_obj[9] = glide_cfg[0];
        state_obj[10] = 0;
        state_obj[11] = 0;
        state_obj[13] = glide_cfg[20];
        state_obj[14] = *zero_ptr;
        state_obj[15] = glide_cfg[18];
        state_obj[16] = glide_cfg[18];
        state_obj[17] = glide_cfg[16];
        state_obj[18] = glide_cfg[15];
        state_obj[19] = 0;
        state_obj[20] = *zero_ptr;
        state_obj[21] = glide_cfg[13];
        state_obj[22] = glide_cfg[13];
        state_obj[23] = glide_cfg[9];
        state_obj[24] = glide_cfg[8];
    }
}
