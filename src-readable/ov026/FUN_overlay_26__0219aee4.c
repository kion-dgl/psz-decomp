// FUN_overlay_26__0219aee4 - readable. matched: src/ov026/FUN_overlay_26__0219aee4.c
/* Deleting destructor for the Stagg flinch AI state. */
#define OV_SELF_0219AEE4
#include "psz_ov026.h"

void *EnemyRioh_StaggFlinchDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
