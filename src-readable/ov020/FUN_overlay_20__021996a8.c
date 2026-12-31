// FUN_overlay_20__021996a8 - readable. matched: src/ov020/FUN_overlay_20__021996a8.c
/* Construct the stomp/bite ground attack AI state and install its vtable. */
#define OV_SELF_021996A8
#include "psz_ov020.h"

void *BossReyburn_StompBiteStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_StompBiteVtable);
    return state_obj;
}
