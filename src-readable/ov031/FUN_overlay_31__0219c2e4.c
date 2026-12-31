// FUN_overlay_31__0219c2e4 - readable. matched: src/ov031/FUN_overlay_31__0219c2e4.c
/* Non-deleting destructor for the falling meteor projectile effect. */
#define OV_SELF_0219C2E4
#include "psz_ov031.h"

char *BossMother_MeteorFxDtor(char *fx)
{
    Gp4_SaveActorBaseDtor(fx);
    return fx;
}
