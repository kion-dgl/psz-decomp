// FUN_overlay_11__0211f17c - readable. matched: src/ov011/FUN_overlay_11__0211f17c.c
/* Return the active keyboard cursor for the current zone, or a lazily initialized fallback cursor. */
#define OV_SELF_0211F17C
#include "psz_ov011.h"

CharCreateKbCursor *CharCreate_KbGetActiveCursor(CharCreateKb *kb)
{
    int zone = kb->active_zone;
    if (zone >= 0 && zone < 2)
        return &kb->cursors[zone];
    if ((g_CharCreate_KbGlobals.cursor_init_flags & 1u) == 0) {
        CharCreate_KbCursorCtor(g_CharCreate_KbFallbackCursor, 1, 1);
        crt_register_atexit(g_CharCreate_KbFallbackCursor, g_CharCreate_KbCursorDtorThumb, g_CharCreate_KbCursorAtExit);
        g_CharCreate_KbGlobals.cursor_init_flags |= 1u;
    }
    return OV_PTR(CharCreateKbCursor *, g_CharCreate_KbFallbackCursor);
}
