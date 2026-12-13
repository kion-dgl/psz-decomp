// FUN_overlay_31__0219c6c0 - readable. matched: src/ov031/FUN_overlay_31__0219c6c0.c
/* Static initializer for shatter debris gravity vector and velocity damping factor. */
#define OV_SELF_0219C6C0
#include "psz_ov031.h"

void BossMother_StaticInitDebrisParams(void)
{
    vec3_set(g_BossMother_DebrisGravity, 0, -221, 0);
    Upper4_StaticFxParam_Init(&g_BossMother_DebrisDamping, 0xf33);
}
