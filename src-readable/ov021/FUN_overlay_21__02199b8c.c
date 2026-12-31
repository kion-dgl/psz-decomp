// FUN_overlay_21__02199b8c - readable. matched: src/ov021/FUN_overlay_21__02199b8c.c
/* Construct Boss AI State 15 (Phase Transform) with its virtual dispatch table. */
#define OV_SELF_02199B8C
#include "psz_ov021.h"

void *BossOctoDiablo_State15PhaseTransformCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State15PhaseTransformVtable);
    return state;
}
