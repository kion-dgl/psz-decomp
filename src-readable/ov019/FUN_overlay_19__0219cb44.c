// FUN_overlay_19__0219cb44 - readable. matched: src/ov019/FUN_overlay_19__0219cb44.c
/* Enter Dark Falz's ground-pillar cast state and start animation 19. */
#define OV_SELF_0219CB44
#include "psz_ov019.h"

void BossDarkFalz_GroundPillarStateEnter(unsigned int *state)
{
    state[3] = 0;
    StageEvent_StartTrack(OV_VPTR(state[1]), 0, 19, DF_FX_ONE, 0);
}
