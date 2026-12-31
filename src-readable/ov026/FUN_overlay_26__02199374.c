// FUN_overlay_26__02199374 - readable. matched: src/ov026/FUN_overlay_26__02199374.c
/* Deleting destructor for the Reyhound spawn AI state. */
#define OV_SELF_02199374
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundSpawnDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
