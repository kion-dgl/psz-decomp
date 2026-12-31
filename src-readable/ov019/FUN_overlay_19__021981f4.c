// FUN_overlay_19__021981f4 - readable. matched: src/ov019/FUN_overlay_19__021981f4.c
/* Scale a motion delta by Dark Falz frame speed and apply it to the actor world position. */
#define OV_SELF_021981F4
#include "psz_ov019.h"

void BossDarkFalz_ApplyScaledMotion(unsigned char *actor, BossDarkFalzVec3 *delta)
{
    int speed_scale = G8EnemyActor_GetSpeed(actor);
    long long scaled_x = OV_S64(delta->x) * speed_scale;
    long long scaled_y = OV_S64(delta->y) * speed_scale;
    long long scaled_z = OV_S64(delta->z) * speed_scale;
    BossDarkFalzVec3 step_vec, next_pos;

    vec3_set(&step_vec, OV_S32((scaled_x + DF_FX_HALF) >> 12),
             OV_S32((scaled_y + DF_FX_HALF) >> 12),
             OV_S32((scaled_z + DF_FX_HALF) >> 12));
    {
        BossDarkFalzVec3 *cur_pos = OV_OFF_T(BossDarkFalzVec3, actor, 56);
        vec3_set(&next_pos, cur_pos->x + step_vec.x, cur_pos->y + step_vec.y, cur_pos->z + step_vec.z);
    }
    G8EnemyActor_SetPos(actor, &next_pos);
}
