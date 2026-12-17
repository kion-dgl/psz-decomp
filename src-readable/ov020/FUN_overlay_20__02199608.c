// FUN_overlay_20__02199608 - readable. matched: src/ov020/FUN_overlay_20__02199608.c
/* Construct the high-altitude sky orbit AI state and install its vtable. */
#define OV_SELF_02199608
#include "psz_ov020.h"

void *BossReyburn_SkyOrbitStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_SkyOrbitVtable);
    return state_obj;
}
