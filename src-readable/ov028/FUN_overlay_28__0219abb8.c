// FUN_overlay_28__0219abb8 - readable. matched: src/ov028/FUN_overlay_28__0219abb8.c
/* Release Izmaela's blast collider when animation action event 3 ends. */
#define OV_SELF_0219ABB8
#include "psz_ov028.h"

void EnemyParu_IzmaelaOnActionEnd(void *actor, int event_code)
{
    if (event_code == 3)
        EnemyParu_IzmaelaReleaseBlastCol(actor);
}
