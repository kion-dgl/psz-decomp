// FUN_overlay_26__0219a26c - readable. matched: src/ov026/FUN_overlay_26__0219a26c.c
/* Deleting destructor for the Hildegigas leap AI state. */
#define OV_SELF_0219A26C
#include "psz_ov026.h"

void *EnemyRioh_HildegigasLeapDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
