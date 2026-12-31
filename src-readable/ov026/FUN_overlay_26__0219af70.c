// FUN_overlay_26__0219af70 - readable. matched: src/ov026/FUN_overlay_26__0219af70.c
/* Deleting destructor for the Stagg death AI state. */
#define OV_SELF_0219AF70
#include "psz_ov026.h"

void *EnemyRioh_StaggDeathDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
