// FUN_overlay_21__02199aec - readable. matched: src/ov021/FUN_overlay_21__02199aec.c
/* Construct Boss AI State 07 (Dive Grab) with its virtual dispatch table. */
#define OV_SELF_02199AEC
#include "psz_ov021.h"

void *BossOctoDiablo_State07DiveGrabCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State07DiveGrabVtable);
    return state;
}
