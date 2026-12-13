// FUN_overlay_19__0219a59c - readable. matched: src/ov019/FUN_overlay_19__0219a59c.c
/* Emit a wall-bounce sound cue for an orbiting orb once at least 20 ticks have elapsed since its last bounce. */
#define OV_SELF_0219A59C
#include "psz_ov019.h"

int BossDarkFalz_OrbitOrbPlayBounceSfx(int *orb, void *actor)
{
    if (orb[26] < 20)
        return 0;
    StageAudio_PlayCueAtPos(actor, 29, 18, orb + 3, 1);
    orb[26] = 0;
    return 1;
}
