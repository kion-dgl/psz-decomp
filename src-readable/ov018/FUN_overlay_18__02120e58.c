// FUN_overlay_18__02120e58 - readable. matched: src/ov018/FUN_overlay_18__02120e58.c
/* Deleting destructor for a keyboard cursor object. */
#define OV_SELF_02120E58
#include "psz_ov018.h"

char *WirelessMenu_KbCursorDeletingDtor(char *cursor)
{
    psz_delete(cursor);
    return cursor;
}
