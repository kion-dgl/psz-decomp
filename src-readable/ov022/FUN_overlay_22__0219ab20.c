// FUN_overlay_22__0219ab20 - readable. matched: src/ov022/FUN_overlay_22__0219ab20.c
/* Release this sub-actor's attached shadow/aura node if present. */
#define OV_SELF_0219AB20
#include "psz_ov022.h"

void BossMech_SubReleaseAuraNode(void **p)
{
    if(p[20]) {
        AuraFx_ReleaseNode(p[20]);
        p[20]=0;
    }
}
