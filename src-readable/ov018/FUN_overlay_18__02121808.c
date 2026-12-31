// FUN_overlay_18__02121808 - readable. matched: src/ov018/FUN_overlay_18__02121808.c
/* Return the active cursor for the current keyboard region, lazily initializing a fallback. */
#define OV_SELF_02121808
#include "psz_ov018.h"

void *WirelessMenu_KbGetActiveCursor(char *kb)
{
    int region_idx = OV_S32_AT(kb, 148);
    if (region_idx >= 0 && region_idx < 2)
        return kb + 96 + region_idx * 20;
    if (!(g_WirelessMenu_KbGlobals.cursor_init_guard & 1)) {
        WirelessMenu_KbCursorCtor(g_WirelessMenu_KbFallbackCursor, 1, 1);
        crt_register_atexit(g_WirelessMenu_KbFallbackCursor, g_WirelessMenu_KbCursorDtorThumb,
                            g_WirelessMenu_KbCursorAtExitNode);
        g_WirelessMenu_KbGlobals.cursor_init_guard |= 1;
    }
    return g_WirelessMenu_KbFallbackCursor;
}
