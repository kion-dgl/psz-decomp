// FUN_overlay_14__0211fcd4 - readable. matched: src/ov014/FUN_overlay_14__0211fcd4.c
/* Set keyboard cursor grid dimensions and reset column and row to zero. */
#define OV_SELF_0211FCD4
#include "psz_ov014.h"

void *MainMenu_KbCursorSetBounds(MainMenuKbCursor *cursor, unsigned int width, unsigned int height)
{
    cursor->col = 0;
    cursor->row = 0;
    cursor->width = OV_S32(width);
    cursor->height = OV_S32(height);
    return cursor;
}
