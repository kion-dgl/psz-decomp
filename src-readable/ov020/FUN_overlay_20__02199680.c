// FUN_overlay_20__02199680 - readable. matched: src/ov020/FUN_overlay_20__02199680.c
/* Construct the ground rush-charge AI state and install its vtable. */
#define OV_SELF_02199680
#include "psz_ov020.h"

void *BossReyburn_RushChargeStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_RushChargeVtable);
    return state_obj;
}
