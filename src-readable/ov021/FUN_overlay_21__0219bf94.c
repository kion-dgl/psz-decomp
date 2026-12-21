// FUN_overlay_21__0219bf94 - readable. matched: src/ov021/FUN_overlay_21__0219bf94.c
/* Construct Tentacle State 04 (Sweep) with its vtable, sentinels, and zeroed attack vectors. */
#define OV_SELF_0219BF94
#include "psz_ov021.h"

int *BossOctoDiablo_TentState04SweepCtor(int *state, void *owner, void *controller)
{
    BossOctoDiablo_TentStateBaseCtor(state, OV_U32(owner), OV_U32(controller));
    state[0] = OV_S32(OV021_ADDR_U32(g_BossOctoDiablo_TentState04SweepVtable));
    state[3] = -1;
    state[4] = -1;
    state[5] = -1;
    state[6] = -1;
    OV021_VEC_AT(state, 28) = OV021_ZERO_VEC_RAW_V;
    OV021_VEC_AT(state, 40) = OV021_ZERO_VEC_RAW_V;
    state[13] = 0;
    return state;
}
