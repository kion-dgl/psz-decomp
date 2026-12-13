// FUN_overlay_31__0219c96c - readable. matched: src/ov031/FUN_overlay_31__0219c96c.c
/* Static initializer for Mother Core close-range threshold distance (0x7000). */
#define OV_SELF_0219C96C
#include "psz_ov031.h"

void BossMother_StaticInitCloseRange(void)
{
    OV031_CALL_STATIC_FX_INIT(&g_BossMother_CloseRangeDist, 0x00007000);
}
