// FUN_overlay_21__02199bdc - readable. matched: src/ov021/FUN_overlay_21__02199bdc.c
/* Construct Boss AI State 19 (Defeat) with its virtual dispatch table. */
#define OV_SELF_02199BDC
#include "psz_ov021.h"

void *BossOctoDiablo_State19DefeatCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State19DefeatVtable);
    return state;
}
