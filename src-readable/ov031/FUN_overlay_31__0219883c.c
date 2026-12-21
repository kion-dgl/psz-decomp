// FUN_overlay_31__0219883c - readable. matched: src/ov031/FUN_overlay_31__0219883c.c
/* Return whether the orbiting orb has reached its combo formation position (state 3). */
#define OV_SELF_0219883C
#include "psz_ov031.h"

int BossMother_OrbPartIsReady(BossMotherOrbPart *orb)
{
    return orb->state == 3;
}
