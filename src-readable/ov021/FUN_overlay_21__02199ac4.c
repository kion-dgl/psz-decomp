// FUN_overlay_21__02199ac4 - readable. matched: src/ov021/FUN_overlay_21__02199ac4.c
/* Construct Boss AI State 05 (Tentacle Slam) with its virtual dispatch table. */
#define OV_SELF_02199AC4
#include "psz_ov021.h"

void *BossOctoDiablo_State05SlamCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State05SlamVtable);
    return state;
}
