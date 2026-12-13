// FUN_overlay_22__0219c404 - readable. matched: src/ov022/FUN_overlay_22__0219c404.c
/* Release the dive trail effect and attack collider on Mobius dive exit. */
#define OV_SELF_0219C404
#include "psz_ov022.h"

void BossMech_MobiusStateDiveExit(char *p)
{
    BossMech_SubReleaseEffect(p,p+ 104);
    BossMech_SubReleaseCollider(p);
}
