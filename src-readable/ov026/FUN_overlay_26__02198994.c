// FUN_overlay_26__02198994 - readable. matched: src/ov026/FUN_overlay_26__02198994.c
/* Deleting destructor for the Usanny wander AI state. */
#define OV_SELF_02198994
#include "psz_ov026.h"

void *EnemyRioh_UsannyWanderDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
