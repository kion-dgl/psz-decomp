// FUN_overlay_14__0211ee7c - readable. matched: src/ov014/FUN_overlay_14__0211ee7c.c
/* Return the active zone's 2D cursor or lazily initialize the shared 1x1 fallback cursor. */
#define OV_SELF_0211EE7C
#include "psz_ov014.h"

void *MainMenu_KbGetActiveCursor(MainMenuKb *kb)
{
    int zone = kb->active_zone;
    if (zone >= 0 && zone < 2)
        return &kb->cursors[zone];
    if (!(g_MainMenu_KbGlobals.cursor_fallback_guard & 1u)) {
        MainMenu_KbCursorCtor(g_MainMenu_KbFallbackCursor, 1, 1);
        crt_register_atexit(g_MainMenu_KbFallbackCursor, g_MainMenu_KbCursorDtorThumb, g_MainMenu_KbCursorAtExitNode);
        g_MainMenu_KbGlobals.cursor_fallback_guard |= 1u;
    }
    return g_MainMenu_KbFallbackCursor;
}
