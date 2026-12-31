// FUN_overlay_31__0219c0a8 - readable. matched: src/ov031/FUN_overlay_31__0219c0a8.c
/* Deleting destructor for the meteor target reticle effect. */
#define OV_SELF_0219C0A8
#include "psz_ov031.h"

char *BossMother_ReticleFxDelDtor(char *fx)
{
    Gp4_SaveActorBaseDtor(fx);
    psz_delete(fx);
    return fx;
}
