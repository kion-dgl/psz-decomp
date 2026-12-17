// FUN_overlay_10__0211e7cc - readable. matched: src/ov010/FUN_overlay_10__0211e7cc.c
/* Deleting destructor for a 2D keyboard cursor object. */
#define OV_SELF_0211E7CC
#include "psz_ov010.h"

char *WifiMenu_KbCursor_DeletingDtor(char *cursor)
{
    psz_delete(cursor);
    return cursor;
}
