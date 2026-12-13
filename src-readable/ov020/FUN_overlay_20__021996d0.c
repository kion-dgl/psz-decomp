// FUN_overlay_20__021996d0 - readable. matched: src/ov020/FUN_overlay_20__021996d0.c
/* Construct the aerial fireball-barrage AI state and install its vtable. */
#define OV_SELF_021996D0
#include "psz_ov020.h"

void *BossReyburn_AerialBarrageStateCtor(unsigned int *state_obj)
{
    BossReyburn_AiStateBaseCtor(state_obj);
    state_obj[0] = OV020_ADDR_U32(g_BossReyburn_AerialBarrageVtable);
    return state_obj;
}
