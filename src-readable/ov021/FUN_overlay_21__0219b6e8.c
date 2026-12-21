// FUN_overlay_21__0219b6e8 - readable. matched: src/ov021/FUN_overlay_21__0219b6e8.c
/* Construct Tentacle State 00 (Idle) with its vtable. */
#define OV_SELF_0219B6E8
#include "psz_ov021.h"

void *BossOctoDiablo_TentState00IdleCtor(unsigned int *state, unsigned int owner, unsigned int controller)
{
    BossOctoDiablo_TentStateBaseCtor(state, owner, controller);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_TentState00IdleVtable);
    return state;
}
