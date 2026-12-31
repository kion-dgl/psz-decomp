// FUN_overlay_25__02199c68 - readable. matched: src/ov025/FUN_overlay_25__02199c68.c
/* Advance the Frog actor position by one hop velocity step. */
#define OV_SELF_02199C68
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_FrogStepHop(EnemyOzetteFrogHopObj *actor)
{
    EnemyOzetteVec3 next_pos;
    const EnemyOzetteVec3 &cur_pos = actor->get_pos();
    vec3_set(&next_pos, cur_pos.x + actor->hop_x, cur_pos.y + actor->hop_y, cur_pos.z + actor->hop_z);
    G8EnemyActor_SetPos(actor, &next_pos);
}

#ifdef __cplusplus
}
#endif
