// FUN_overlay_21__0219d27c - readable. matched: src/ov021/FUN_overlay_21__0219d27c.c
/* Release the active collider slot when exiting Tentacle State 08 (Wave). */
#define OV_SELF_0219D27C
#include "psz_ov021.h"

void BossOctoDiablo_TentState08WaveExit(unsigned int *state)
{
    if (state[6] != BOSS_OCTO_INVALID_HANDLE) {
        ColliderPool_ReleaseSlot(OV_VPTR(state[1]), OV_S32(state[6]));
        state[6] = BOSS_OCTO_INVALID_HANDLE;
    }
}
