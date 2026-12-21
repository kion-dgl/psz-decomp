// FUN_overlay_23__02199578 - readable. matched: src/ov023/FUN_overlay_23__02199578.c
/* Pick a randomized rotated offset destination and start Booma walk. */
#define OV_SELF_02199578
#include "psz_ov023.h"

void EnemyTower_BoomaWanderEnter(unsigned char *state_obj)
{
    unsigned char *actor_obj = OV023_U8_PTR_AT(state_obj, 4);
    unsigned short rand_yaw;
    EnemyTowerVec3 dest_pos, wander_off;

    StageEvent_StartTrack(actor_obj, 0, 2, ENEMY_TOWER_FX_ONE, 0);
    rand_yaw = OV_U16(StageActor_RandRange(actor_obj, 65536));
    wander_off = g_EnemyTower_BoomaWanderOffset;
    Math_RotateVecY(&wander_off, rand_yaw);
    G10_Vec3Add(&dest_pos, OV023_VEC3_PTR(actor_obj, 56), &wander_off);
    OV023_VEC3_AT(state_obj, 16) = dest_pos;
    OV_S32_AT(state_obj, 12) = 0;
}
