// FUN_overlay_26__02198b0c - readable. matched: src/ov026/FUN_overlay_26__02198b0c.c
/* Deleting destructor for the Usanny idle AI state. */
#define OV_SELF_02198B0C
#include "psz_ov026.h"

void *EnemyRioh_UsannyIdleDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
