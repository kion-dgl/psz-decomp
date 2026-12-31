// FUN_overlay_26__02199d40 - readable. matched: src/ov026/FUN_overlay_26__02199d40.c
/* Deleting destructor for the Hildegigas spawn AI state. */
#define OV_SELF_02199D40
#include "psz_ov026.h"

void *EnemyRioh_HildegigasSpawnDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
