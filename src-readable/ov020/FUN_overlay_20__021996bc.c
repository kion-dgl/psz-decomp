// FUN_overlay_20__021996bc - readable. matched: src/ov020/FUN_overlay_20__021996bc.c
/* Construct the ground walk/stalk AI state and install its vtable. */
#define OV_SELF_021996BC
#include "psz_ov020.h"

void *BossReyburn_WalkStalkStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_WalkStalkVtable);
    return state_obj;
}
