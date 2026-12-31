// FUN_overlay_19__0219ae48 - readable. matched: src/ov019/FUN_overlay_19__0219ae48.c
/* Construct Dark Falz's ground-pillar AI state handler. */
#define OV_SELF_0219AE48
#include "psz_ov019.h"

void *BossDarkFalz_GroundPillarStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_GroundPillarStateVt);
    return state;
}
