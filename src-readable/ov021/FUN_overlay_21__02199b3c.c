// FUN_overlay_21__02199b3c - readable. matched: src/ov021/FUN_overlay_21__02199b3c.c
/* Construct Boss AI State 11 (Grab Throw B) with its virtual dispatch table. */
#define OV_SELF_02199B3C
#include "psz_ov021.h"

void *BossOctoDiablo_State11GrabThrowBCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State11GrabThrowBVtable);
    return state;
}
