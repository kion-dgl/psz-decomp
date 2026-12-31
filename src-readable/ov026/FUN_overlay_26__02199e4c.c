// FUN_overlay_26__02199e4c - readable. matched: src/ov026/FUN_overlay_26__02199e4c.c
/* Deleting destructor for the Hildegigas punch AI state. */
#define OV_SELF_02199E4C
#include "psz_ov026.h"

void *EnemyRioh_HildegigasPunchDelDtor(void *state)
{
    psz_delete(state);
    return state;
}
