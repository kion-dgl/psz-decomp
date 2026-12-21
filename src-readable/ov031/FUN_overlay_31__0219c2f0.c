// FUN_overlay_31__0219c2f0 - readable. matched: src/ov031/FUN_overlay_31__0219c2f0.c
/* Deleting destructor for the falling meteor projectile effect. */
#define OV_SELF_0219C2F0
#include "psz_ov031.h"

char *BossMother_MeteorFxDelDtor(char *fx)
{
    Gp4_SaveActorBaseDtor(fx);
    psz_delete(fx);
    return fx;
}
