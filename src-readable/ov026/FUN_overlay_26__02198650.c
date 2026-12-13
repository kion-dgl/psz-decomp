// FUN_overlay_26__02198650 - readable. matched: src/ov026/FUN_overlay_26__02198650.c
/* Deleting destructor for the Usanny attack AI state. */
#define OV_SELF_02198650
#include "psz_ov026.h"

void *EnemyRioh_UsannyAttackDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
