// FUN_overlay_20__021996e4 - readable. matched: src/ov020/FUN_overlay_20__021996e4.c
/* Construct the turn-to-target AI state and install its vtable. */
#define OV_SELF_021996E4
#include "psz_ov020.h"

void *BossReyburn_TurnToTargetStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_TurnToTargetVtable);
    return state_obj;
}
