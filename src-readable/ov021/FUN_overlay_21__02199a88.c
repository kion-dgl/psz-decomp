// FUN_overlay_21__02199a88 - readable. matched: src/ov021/FUN_overlay_21__02199a88.c
/* Construct Boss AI State 02 (Idle) with its virtual dispatch table. */
#define OV_SELF_02199A88
#include "psz_ov021.h"

void *BossOctoDiablo_State02IdleCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State02IdleVtable);
    return state;
}
