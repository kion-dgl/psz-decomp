// FUN_overlay_20__021995f4 - readable. matched: src/ov020/FUN_overlay_20__021995f4.c
/* Construct the aerial takeoff AI state and install its vtable. */
#define OV_SELF_021995F4
#include "psz_ov020.h"

void *BossReyburn_TakeoffStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_TakeoffVtable);
    return state_obj;
}
