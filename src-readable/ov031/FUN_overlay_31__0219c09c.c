// FUN_overlay_31__0219c09c - readable. matched: src/ov031/FUN_overlay_31__0219c09c.c
/* Non-deleting destructor for the meteor target reticle effect. */
#define OV_SELF_0219C09C
#include "psz_ov031.h"

char *BossMother_ReticleFxDtor(char *fx)
{
    Gp4_SaveActorBaseDtor(fx);
    return fx;
}
