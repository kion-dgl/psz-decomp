// FUN_overlay_30__0219a36c - readable. matched: src/ov030/FUN_overlay_30__0219a36c.c
/* Return 1 if Phobos currently holds its blade (not in boomerang flight). */
#define OV_SELF_0219A36C
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyShrine_PhobosIsBladeHeld(EnemyShrinePhobosActor *actor)
{
    EnemyShrinePhobosBlade *blade = actor->blade;
    int in_flight = 1;
    if ((blade->flags & 1u) == 0)
        in_flight = 0;
    if (in_flight == 0)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
