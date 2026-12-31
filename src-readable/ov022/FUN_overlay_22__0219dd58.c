// FUN_overlay_22__0219dd58 - readable. matched: src/ov022/FUN_overlay_22__0219dd58.c
/* Restore shadow flag and release sweep collider and trail effect on exit. */
#define OV_SELF_0219DD58
#include "psz_ov022.h"

void BossMech_ChaosStateSweepExit(char *p)
{
    *OV_PTR(unsigned int *, (p+ 160))=1;
    BossMech_SubReleaseCollider(p);
    BossMech_SubReleaseEffect(p,p+ 172);
}
