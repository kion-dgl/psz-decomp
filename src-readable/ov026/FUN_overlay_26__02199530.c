// FUN_overlay_26__02199530 - readable. matched: src/ov026/FUN_overlay_26__02199530.c
/* Deleting destructor for the Reyhound lunge AI state. */
#define OV_SELF_02199530
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundLungeDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
