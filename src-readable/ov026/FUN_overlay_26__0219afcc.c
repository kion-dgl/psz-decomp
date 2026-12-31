// FUN_overlay_26__0219afcc - readable. matched: src/ov026/FUN_overlay_26__0219afcc.c
/* Deleting destructor for the Stagg idle AI state. */
#define OV_SELF_0219AFCC
#include "psz_ov026.h"

void *EnemyRioh_StaggIdleDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
