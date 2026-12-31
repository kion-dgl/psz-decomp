// FUN_overlay_26__02199454 - readable. matched: src/ov026/FUN_overlay_26__02199454.c
/* Deleting destructor for the Reyhound strafe AI state. */
#define OV_SELF_02199454
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundStrafeDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
