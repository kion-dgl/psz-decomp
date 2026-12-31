// FUN_overlay_26__02199e8c - readable. matched: src/ov026/FUN_overlay_26__02199e8c.c
/* Deleting destructor for the Hildegigas flinch AI state. */
#define OV_SELF_02199E8C
#include "psz_ov026.h"

void *EnemyRioh_HildegigasFlinchDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
