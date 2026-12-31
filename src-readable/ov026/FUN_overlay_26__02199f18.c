// FUN_overlay_26__02199f18 - readable. matched: src/ov026/FUN_overlay_26__02199f18.c
/* Deleting destructor for the Hildegigas death AI state. */
#define OV_SELF_02199F18
#include "psz_ov026.h"

void *EnemyRioh_HildegigasDeathDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
