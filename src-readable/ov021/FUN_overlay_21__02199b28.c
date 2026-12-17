// FUN_overlay_21__02199b28 - readable. matched: src/ov021/FUN_overlay_21__02199b28.c
/* Construct Boss AI State 10 (Grab Throw A) with its virtual dispatch table. */
#define OV_SELF_02199B28
#include "psz_ov021.h"

void *BossOctoDiablo_State10GrabThrowACtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State10GrabThrowAVtable);
    return state;
}
