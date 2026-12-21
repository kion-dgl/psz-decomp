// FUN_overlay_20__0219b200 - readable. matched: src/ov020/FUN_overlay_20__0219b200.c
/* Initialize swoop-dive collider handle, timer, and descending flight spline. */
#define OV_SELF_0219B200
#include "psz_ov020.h"

void BossReyburn_SwoopDiveEnter(unsigned int *p) { BossReyburn_SwoopDiveBuildSpline(p); p[3]=0; p[14]=g_BossReyburn_InvalidHandleB; p[15]=g_BossReyburn_ZeroFx; }
