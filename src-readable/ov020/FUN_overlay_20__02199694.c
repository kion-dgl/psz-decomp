// FUN_overlay_20__02199694 - readable. matched: src/ov020/FUN_overlay_20__02199694.c
/* Construct the roar/taunt AI state and install its vtable. */
#define OV_SELF_02199694
#include "psz_ov020.h"

void *BossReyburn_RoarStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_RoarVtable);
    return state_obj;
}
