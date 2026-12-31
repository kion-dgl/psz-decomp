// FUN_overlay_26__0219a12c - readable. matched: src/ov026/FUN_overlay_26__0219a12c.c
/* Deleting destructor for the Hildegigas idle AI state. */
#define OV_SELF_0219A12C
#include "psz_ov026.h"

void *EnemyRioh_HildegigasIdleDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
