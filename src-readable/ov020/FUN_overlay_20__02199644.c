// FUN_overlay_20__02199644 - readable. matched: src/ov020/FUN_overlay_20__02199644.c
/* Construct the aerial flame-flyby AI state and install its vtable. */
#define OV_SELF_02199644
#include "psz_ov020.h"

void *BossReyburn_AerialFlybyStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_AerialFlybyVtable);
    return state_obj;
}
