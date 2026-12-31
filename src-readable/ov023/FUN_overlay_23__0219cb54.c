// FUN_overlay_23__0219cb54 - readable. matched: src/ov023/FUN_overlay_23__0219cb54.c
/* Add a displacement vector to Mother position and commit via actor. */
#define OV_SELF_0219CB54
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherApplyPosDelta(unsigned char *actor_obj, const EnemyTowerVec3 *move_delta)
{
    EnemyTowerVec3 next_pos;
    const EnemyTowerVec3 *cur_pos = OV_PTR(const EnemyTowerVec3 *, actor_obj + 56);

    vec3_set(&next_pos, cur_pos->x + move_delta->x, cur_pos->y + move_delta->y, cur_pos->z + move_delta->z);
    G8EnemyActor_SetPos(actor_obj, &next_pos);
}

#ifdef __cplusplus
}
#endif
