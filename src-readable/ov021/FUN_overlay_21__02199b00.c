// FUN_overlay_21__02199b00 - readable. matched: src/ov021/FUN_overlay_21__02199b00.c
/* Construct Boss AI State 08 (Grab Recover) with its virtual dispatch table. */
#define OV_SELF_02199B00
#include "psz_ov021.h"

void *BossOctoDiablo_State08GrabRecoverCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State08GrabRecoverVtable);
    return state;
}
