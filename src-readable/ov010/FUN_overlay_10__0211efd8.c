// FUN_overlay_10__0211efd8 - readable. matched: src/ov010/FUN_overlay_10__0211efd8.c
/* Return the active 2D cursor for the current keyboard zone, or a lazy static fallback cursor. */
#define OV_SELF_0211EFD8
#include "psz_ov010.h"

void *WifiMenu_Kb_GetActiveCursor(char *kb)
{
    int zone = OV_S32_AT(kb, 148);

    if (zone >= 0 && zone < 2)
        return kb + 96 + zone * 20;
    if (!(g_WifiMenu_KbGlobals.cursorGuard & 1)) {
        WifiMenu_KbCursor_Ctor(OV_VPTR(g_WifiMenu_KbFallbackCursor), 1, 1);
        crt_register_atexit(OV_VPTR(g_WifiMenu_KbFallbackCursor),
                            OV_PTR(WifiMenuObjCb, g_WifiMenu_KbCursorDtorThumb),
                            OV_VPTR(g_WifiMenu_KbCursorAtExitNode));
        g_WifiMenu_KbGlobals.cursorGuard |= 1;
    }
    return OV_VPTR(g_WifiMenu_KbFallbackCursor);
}
