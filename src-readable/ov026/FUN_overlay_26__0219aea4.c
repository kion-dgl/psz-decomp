// FUN_overlay_26__0219aea4 - readable. matched: src/ov026/FUN_overlay_26__0219aea4.c
/* Deleting destructor for the Stagg attack AI state. */
#define OV_SELF_0219AEA4
#include "psz_ov026.h"

void *EnemyRioh_StaggAttackDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
