// FUN_overlay_26__0219ac7c - readable. matched: src/ov026/FUN_overlay_26__0219ac7c.c
/* Deleting destructor for the Stagg spawn AI state. */
#define OV_SELF_0219AC7C
#include "psz_ov026.h"

void *EnemyRioh_StaggSpawnDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
