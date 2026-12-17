// FUN_overlay_14__0211fcb0 - readable. matched: src/ov014/FUN_overlay_14__0211fcb0.c
/* Construct a 2D keyboard cursor with its vtable, width/height bounds, and zeroed coordinates. */
#define OV_SELF_0211FCB0
#include "psz_ov014.h"

void *MainMenu_KbCursorCtor(MainMenuKbCursor *cursor, unsigned int width, unsigned int height)
{
    cursor->vtable = OV_U32(g_MainMenu_KbCursorVtable);
    cursor->width = OV_S32(width);
    cursor->height = OV_S32(height);
    cursor->col = 0;
    cursor->row = 0;
    return cursor;
}
