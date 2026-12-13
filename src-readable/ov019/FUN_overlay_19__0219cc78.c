// FUN_overlay_19__0219cc78 - readable. matched: src/ov019/FUN_overlay_19__0219cc78.c
/* Enter Dark Falz's idle/taunt state, playing one-time roar animation 23 on command 16 or idle animation 1. */
#define OV_SELF_0219CC78
#include "psz_ov019.h"

void BossDarkFalz_IdleStateEnter(unsigned int *state)
{
    int anim_id = 1;
    void *actor = OV_VPTR(state[1]);

    if (OV_S8_AT(state[2], 100) == 16 && !state[3]) {
        anim_id = 23;
        state[3] = 1;
    }
    StageEvent_StartTrack(actor, 0, anim_id, DF_FX_ONE, 0);
}
