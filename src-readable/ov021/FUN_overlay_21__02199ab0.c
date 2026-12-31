// FUN_overlay_21__02199ab0 - readable. matched: src/ov021/FUN_overlay_21__02199ab0.c
/* Construct Boss AI State 04 (Turn To Target) with its virtual dispatch table. */
#define OV_SELF_02199AB0
#include "psz_ov021.h"

void *BossOctoDiablo_State04TurnCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State04TurnVtable);
    return state;
}
