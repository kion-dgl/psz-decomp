// FUN_overlay_21__02199b50 - readable. matched: src/ov021/FUN_overlay_21__02199b50.c
/* Construct Boss AI State 12 (Charge Sweep) with its virtual dispatch table. */
#define OV_SELF_02199B50
#include "psz_ov021.h"

void *BossOctoDiablo_State12ChargeSweepCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State12ChargeSweepVtable);
    return state;
}
