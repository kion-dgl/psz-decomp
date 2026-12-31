// FUN_overlay_18__021239a0 - readable. matched: src/ov018/FUN_overlay_18__021239a0.c
/* Static initializer that invokes the draft profile constructor on overlay load. */
#define OV_SELF_021239A0
#include "psz_ov018.h"

void *WirelessMenu_InitAppearanceStatic(void)
{
    return OV018_CALL_THUMB_ADDR(g_WirelessMenu_ProfileInitThumb, &g_WirelessMenu_DraftProfile);
}
