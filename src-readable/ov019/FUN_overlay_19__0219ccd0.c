// FUN_overlay_19__0219ccd0 - readable. matched: src/ov019/FUN_overlay_19__0219ccd0.c
/* Enter Dark Falz's pursue state, starting movement animation 2 and resetting its counter. */
#define OV_SELF_0219CCD0
#include "psz_ov019.h"

void BossDarkFalz_PursueStateEnter(unsigned int *state)
{
    StageEvent_StartTrack(OV_VPTR(state[1]), 0, 2, DF_FX_ONE, 0);
    state[3] = 0;
}
