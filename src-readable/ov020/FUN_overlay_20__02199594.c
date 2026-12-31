// FUN_overlay_20__02199594 - readable. matched: src/ov020/FUN_overlay_20__02199594.c
/* Construct the intro fly-in AI state and install its vtable. */
#define OV_SELF_02199594
#include "psz_ov020.h"

void *BossReyburn_IntroFlyStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_IntroFlyVtable);
    return state_obj;
}
