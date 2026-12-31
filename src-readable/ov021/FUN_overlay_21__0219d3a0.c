// FUN_overlay_21__0219d3a0 - readable. matched: src/ov021/FUN_overlay_21__0219d3a0.c
/* Construct Tentacle State 10 (Flinch) with its vtable and three sentinel words. */
#define OV_SELF_0219D3A0
#include "psz_ov021.h"

void *BossOctoDiablo_TentState10FlinchCtor(unsigned int *state, unsigned int owner, unsigned int controller)
{
    BossOctoDiablo_TentStateBaseCtor(state, owner, controller);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_TentState10FlinchVtable);
    state[3] = BOSS_OCTO_INVALID_HANDLE;
    state[4] = BOSS_OCTO_INVALID_HANDLE;
    state[5] = BOSS_OCTO_INVALID_HANDLE;
    return state;
}
