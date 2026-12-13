// FUN_overlay_20__021995b8 - readable. matched: src/ov020/FUN_overlay_20__021995b8.c
/* Construct the ground stand-idle AI state and install its vtable. */
#define OV_SELF_021995B8
#include "psz_ov020.h"

void *BossReyburn_StandIdleStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_StandIdleVtable);
    return state_obj;
}
