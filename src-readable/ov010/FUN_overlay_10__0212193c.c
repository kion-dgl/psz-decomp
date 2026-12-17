// FUN_overlay_10__0212193c - readable. matched: src/ov010/FUN_overlay_10__0212193c.c
/* Deleting destructor for the main Wifi profile menu. */
#define OV_SELF_0212193C
#include "psz_ov010.h"

char *WifiMenu_ProfileMenu_DeletingDtor(char *menu)
{
    WifiMenu_Panel_Dtor(menu);
    psz_delete(menu);
    return menu;
}
