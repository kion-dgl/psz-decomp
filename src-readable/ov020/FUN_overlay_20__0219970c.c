// FUN_overlay_20__0219970c - readable. matched: src/ov020/FUN_overlay_20__0219970c.c
/* Construct the leap-slam AI state and install its vtable. */
#define OV_SELF_0219970C
#include "psz_ov020.h"

void *BossReyburn_LeapSlamStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_LeapSlamVtable);
    return state_obj;
}
