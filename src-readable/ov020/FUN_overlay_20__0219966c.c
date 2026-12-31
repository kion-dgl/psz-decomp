// FUN_overlay_20__0219966c - readable. matched: src/ov020/FUN_overlay_20__0219966c.c
/* Construct the sweeping flame-breath AI state and install its vtable. */
#define OV_SELF_0219966C
#include "psz_ov020.h"

void *BossReyburn_SweepBreathStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_SweepBreathVtable);
    return state_obj;
}
