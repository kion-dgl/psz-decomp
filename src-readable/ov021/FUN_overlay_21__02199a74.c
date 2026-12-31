// FUN_overlay_21__02199a74 - readable. matched: src/ov021/FUN_overlay_21__02199a74.c
/* Construct Boss AI State 01 (Phase Emerge) with its virtual dispatch table. */
#define OV_SELF_02199A74
#include "psz_ov021.h"

void *BossOctoDiablo_State01PhaseEmergeCtor(unsigned int *state)
{
    BossOctoDiablo_StateBaseCtor(state);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_State01PhaseEmergeVtable);
    return state;
}
