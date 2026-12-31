// FUN_overlay_20__0219961c - readable. matched: src/ov020/FUN_overlay_20__0219961c.c
/* Construct the landing descent AI state and install its vtable. */
#define OV_SELF_0219961C
#include "psz_ov020.h"

void *BossReyburn_LandingStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_LandingVtable);
    return state_obj;
}
