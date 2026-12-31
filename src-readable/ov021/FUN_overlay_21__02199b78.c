// FUN_overlay_21__02199b78 - readable. matched: src/ov021/FUN_overlay_21__02199b78.c
/* Construct Boss AI State 14 (Slide Attack) with its virtual dispatch table. */
#define OV_SELF_02199B78
#include "psz_ov021.h"

void *BossOctoDiablo_State14SlideAttackCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State14SlideAttackVtable);
    return state;
}
