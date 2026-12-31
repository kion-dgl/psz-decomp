// FUN_overlay_21__02199a50 - readable. matched: src/ov021/FUN_overlay_21__02199a50.c
/* Construct Boss AI State 00 (Intro) with its virtual dispatch table. */
#define OV_SELF_02199A50
#include "psz_ov021.h"

void *BossOctoDiablo_State00IntroCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State00IntroVtable);
    return state;
}
