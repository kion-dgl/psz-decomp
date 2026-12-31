// FUN_overlay_24__021990a0 - readable. matched: src/ov024/FUN_overlay_24__021990a0.c
/* Translate the Lion actor's position by a fixed-point world delta vector. */
#define OV_SELF_021990A0
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyGurhacia_LionActor_AddPositionDelta(EnemyGurhaciaLionActor *actor,
                                              const EnemyGurhaciaVec3 *delta)
{
    EnemyGurhaciaVec3 next_pos;
    const EnemyGurhaciaVec3 *cur_pos = &actor->pos;
    vec3_set(&next_pos, cur_pos->x + delta->x, cur_pos->y + delta->y, cur_pos->z + delta->z);
    G8EnemyActor_SetPos(actor, &next_pos);
}

#ifdef __cplusplus
}
#endif
