// FUN_overlay_26__02198cc8 - readable. matched: src/ov026/FUN_overlay_26__02198cc8.c
/* Deleting destructor for the Reyhound circle AI state. */
#define OV_SELF_02198CC8
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundCircleDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
