// FUN_overlay_20__0219b298 - readable. matched: src/ov020/FUN_overlay_20__0219b298.c
/* Release the active swoop-dive attack collider slot on state exit. */
#define OV_SELF_0219B298
#include "psz_ov020.h"

void BossReyburn_SwoopDiveExit(unsigned int *p) { ColliderPool_ReleaseSlot(OV_VPTR(p[1]),p[14]); p[14]=g_BossReyburn_InvalidHandleB; }
