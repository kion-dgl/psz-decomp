// FUN_overlay_26__02198500 - readable. matched: src/ov026/FUN_overlay_26__02198500.c
/* Deleting destructor for the Usanny chase AI state. */
#define OV_SELF_02198500
#include "psz_ov026.h"

void *EnemyRioh_UsannyChaseDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
