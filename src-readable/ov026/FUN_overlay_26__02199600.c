// FUN_overlay_26__02199600 - readable. matched: src/ov026/FUN_overlay_26__02199600.c
/* Deleting destructor for the Reyhound death AI state. */
#define OV_SELF_02199600
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundDeathDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
