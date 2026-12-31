// FUN_overlay_21__02199bb4 - readable. matched: src/ov021/FUN_overlay_21__02199bb4.c
/* Construct Boss AI State 17 (Ink Burst) with its virtual dispatch table. */
#define OV_SELF_02199BB4
#include "psz_ov021.h"

void *BossOctoDiablo_State17InkBurstCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State17InkBurstVtable);
    return state;
}
