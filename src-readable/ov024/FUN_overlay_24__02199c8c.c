// FUN_overlay_24__02199c8c - readable. matched: src/ov024/FUN_overlay_24__02199c8c.c
/* Delete the Lion breath-attack AI state object. */
#define OV_SELF_02199C8C
#include "psz_ov024.h"

void *EnemyGurhacia_LionBreathState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
