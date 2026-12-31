// FUN_overlay_21__0219b728 - readable. matched: src/ov021/FUN_overlay_21__0219b728.c
/* Construct Tentacle State 01 (Emerge) with its vtable. */
#define OV_SELF_0219B728
#include "psz_ov021.h"

void *BossOctoDiablo_TentState01EmergeCtor(unsigned int *state, unsigned int owner, unsigned int controller)
{
    BossOctoDiablo_TentStateBaseCtor(state, owner, controller);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_TentState01EmergeVtable);
    return state;
}
