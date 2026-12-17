// FUN_overlay_26__02198354 - readable. matched: src/ov026/FUN_overlay_26__02198354.c
/* Deleting destructor for the Usanny spawn AI state. */
#define OV_SELF_02198354
#include "psz_ov026.h"

void *EnemyRioh_UsannySpawnDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
