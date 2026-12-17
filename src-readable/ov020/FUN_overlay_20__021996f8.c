// FUN_overlay_20__021996f8 - readable. matched: src/ov020/FUN_overlay_20__021996f8.c
/* Construct the flinch/hit-react AI state and install its vtable. */
#define OV_SELF_021996F8
#include "psz_ov020.h"

void *BossReyburn_FlinchStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_FlinchVtable);
    return state_obj;
}
