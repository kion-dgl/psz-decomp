// FUN_overlay_30__02198544 - readable. matched: src/ov030/FUN_overlay_30__02198544.c
/* Return 1 if Eulid current HP is strictly below half of max HP (enraged threshold). */
#define OV_SELF_02198544
#include "psz_ov030.h"

int EnemyShrine_EulidIsEnraged(EnemyShrineActor *actor)
{
    short *max_hp_ptr = &actor->max_hp;
    int *cur_hp_ptr;
    if (max_hp_ptr == 0)
        return 0;
    cur_hp_ptr = &actor->cur_hp;
    if (cur_hp_ptr == 0)
        return 0;
    if ((*max_hp_ptr >> 1) > *cur_hp_ptr)
        return 1;
    return 0;
}
