// FUN_overlay_20__021995e0 - readable. matched: src/ov020/FUN_overlay_20__021995e0.c
/* Construct the defeat/death AI state and install its vtable. */
#define OV_SELF_021995E0
#include "psz_ov020.h"

void *BossReyburn_DeathStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_DeathVtable);
    return state_obj;
}
