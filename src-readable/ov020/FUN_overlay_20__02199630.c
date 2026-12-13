// FUN_overlay_20__02199630 - readable. matched: src/ov020/FUN_overlay_20__02199630.c
/* Construct the aerial swoop-dive crash AI state and install its vtable. */
#define OV_SELF_02199630
#include "psz_ov020.h"

void *BossReyburn_SwoopDiveStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_SwoopDiveVtable);
    return state_obj;
}
