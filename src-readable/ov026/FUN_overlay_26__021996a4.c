// FUN_overlay_26__021996a4 - readable. matched: src/ov026/FUN_overlay_26__021996a4.c
/* Deleting destructor for the Hildegigas chase AI state. */
#define OV_SELF_021996A4
#include "psz_ov026.h"

void *EnemyRioh_HildegigasChaseDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
