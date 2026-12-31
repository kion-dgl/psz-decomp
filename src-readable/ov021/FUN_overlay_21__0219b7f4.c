// FUN_overlay_21__0219b7f4 - readable. matched: src/ov021/FUN_overlay_21__0219b7f4.c
/* Construct Tentacle State 02 (Track) with its vtable, cleared counters, and sentinel handle. */
#define OV_SELF_0219B7F4
#include "psz_ov021.h"

void *BossOctoDiablo_TentState02TrackCtor(unsigned int *state, unsigned int owner, unsigned int controller)
{
    BossOctoDiablo_TentStateBaseCtor(state, owner, controller);
    state[0] = OV021_ADDR_U32(g_BossOctoDiablo_TentState02TrackVtable);
    state[3] = 0;
    state[4] = 0;
    state[5] = 0;
    state[6] = BOSS_OCTO_INVALID_HANDLE;
    return state;
}
