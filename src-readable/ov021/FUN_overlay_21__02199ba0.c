// FUN_overlay_21__02199ba0 - readable. matched: src/ov021/FUN_overlay_21__02199ba0.c
/* Construct Boss AI State 16 (Vortex Spin) with its virtual dispatch table. */
#define OV_SELF_02199BA0
#include "psz_ov021.h"

void *BossOctoDiablo_State16VortexSpinCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State16VortexSpinVtable);
    return state;
}
