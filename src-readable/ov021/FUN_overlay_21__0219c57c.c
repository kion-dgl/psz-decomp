// FUN_overlay_21__0219c57c - readable. matched: src/ov021/FUN_overlay_21__0219c57c.c
/* Release the active collider slot when exiting Tentacle State 05 (Thrust). */
#define OV_SELF_0219C57C
#include "psz_ov021.h"

void BossOctoDiablo_TentState05ThrustExit(unsigned int *state)
{
    if (state[6] != BOSS_OCTO_INVALID_HANDLE) {
        ColliderPool_ReleaseSlot(OV_VPTR(state[1]), OV_S32(state[6]));
        state[6] = BOSS_OCTO_INVALID_HANDLE;
    }
}
