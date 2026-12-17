// FUN_overlay_28__0219ab6c - readable. matched: src/ov028/FUN_overlay_28__0219ab6c.c
/* Dispatch Izmaela animation events for ranged shots, orb launch, detonation, and blast collider. */
#define OV_SELF_0219AB6C
#include "psz_ov028.h"

void EnemyParu_IzmaelaOnAnimEvent(void *actor, unsigned int event_code)
{
    switch (event_code) {
    case 6:
        EnemyParu_IzmaelaFireShot(actor);
        break;
    case 4:
        EnemyParu_IzmaelaLaunchOrb(actor);
        break;
    case 2:
        EnemyParu_IzmaelaDetonateOrb(actor);
        break;
    case 1:
        EnemyParu_IzmaelaSpawnBurstFx(actor);
        break;
    case 3:
        EnemyParu_IzmaelaSpawnBlastCol(actor);
        break;
    default:
        break;
    }
}
