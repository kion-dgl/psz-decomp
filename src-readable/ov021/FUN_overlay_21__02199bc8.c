// FUN_overlay_21__02199bc8 - readable. matched: src/ov021/FUN_overlay_21__02199bc8.c
/* Construct Boss AI State 18 (Roar Taunt) with its virtual dispatch table. */
#define OV_SELF_02199BC8
#include "psz_ov021.h"

void *BossOctoDiablo_State18RoarTauntCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State18RoarTauntVtable);
    return state;
}
