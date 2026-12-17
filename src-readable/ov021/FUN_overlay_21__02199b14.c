// FUN_overlay_21__02199b14 - readable. matched: src/ov021/FUN_overlay_21__02199b14.c
/* Construct Boss AI State 09 (Grab Hold) with its virtual dispatch table. */
#define OV_SELF_02199B14
#include "psz_ov021.h"

void *BossOctoDiablo_State09GrabHoldCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State09GrabHoldVtable);
    return state;
}
