// FUN_overlay_21__02199a9c - readable. matched: src/ov021/FUN_overlay_21__02199a9c.c
/* Construct Boss AI State 03 (Wait/Submerge) with its virtual dispatch table. */
#define OV_SELF_02199A9C
#include "psz_ov021.h"

void *BossOctoDiablo_State03WaitCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State03WaitVtable);
    return state;
}
