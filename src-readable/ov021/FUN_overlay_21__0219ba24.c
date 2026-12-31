// FUN_overlay_21__0219ba24 - readable. matched: src/ov021/FUN_overlay_21__0219ba24.c
/* Construct Tentacle State 03 (Slam) with its vtable, handle sentinels, and zero vectors. */
#define OV_SELF_0219BA24
#include "psz_ov021.h"

int *BossOctoDiablo_TentState03SlamCtor(int *state, void *owner, void *controller)
{
    BossOctoDiablo_TentStateBaseCtor(state, OV_U32(owner), OV_U32(controller));
    state[0] = OV_S32(OV021_ADDR_U32(g_BossOctoDiablo_TentState03SlamVtable));
    state[3] = -1;
    state[4] = 0;
    state[5] = 0;
    state[6] = 0;
    state[7] = 0;
    state[8] = -1;
    state[9] = g_BossOctoDiablo_DefaultHandleToken;
    state[10] = g_BossOctoDiablo_InvalidHandleId;
    OV021_VECARR_AT(state, 44) = OV021_ZERO_VEC_ARR;
    OV021_VECARR_AT(state, 56) = OV021_ZERO_VEC_ARR;
    state[17] = 0;
    return state;
}
