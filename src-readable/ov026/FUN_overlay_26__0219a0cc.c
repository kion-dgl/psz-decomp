// FUN_overlay_26__0219a0cc - readable. matched: src/ov026/FUN_overlay_26__0219a0cc.c
/* Deleting destructor for the Hildegigas rush AI state. */
#define OV_SELF_0219A0CC
#include "psz_ov026.h"

void *EnemyRioh_HildegigasRushDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
