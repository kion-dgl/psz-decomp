// FUN_overlay_26__021985d0 - readable. matched: src/ov026/FUN_overlay_26__021985d0.c
/* Deleting destructor for the Usanny death AI state. */
#define OV_SELF_021985D0
#include "psz_ov026.h"

void *EnemyRioh_UsannyDeathDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
