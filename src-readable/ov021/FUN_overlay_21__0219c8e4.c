// FUN_overlay_21__0219c8e4 - readable. matched: src/ov021/FUN_overlay_21__0219c8e4.c
/* Release the active collider slot when exiting Tentacle State 06 (Whip). */
#define OV_SELF_0219C8E4
#include "psz_ov021.h"

void BossOctoDiablo_TentState06WhipExit(unsigned int *state)
{
    if (state[6] != BOSS_OCTO_INVALID_HANDLE) {
        ColliderPool_ReleaseSlot(OV_VPTR(state[1]), OV_S32(state[6]));
        state[6] = BOSS_OCTO_INVALID_HANDLE;
    }
}
