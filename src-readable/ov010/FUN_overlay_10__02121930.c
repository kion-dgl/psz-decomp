// FUN_overlay_10__02121930 - readable. matched: src/ov010/FUN_overlay_10__02121930.c
/* Non-deleting destructor for the main Wifi profile menu. */
#define OV_SELF_02121930
#include "psz_ov010.h"

char *WifiMenu_ProfileMenu_Dtor(char *menu)
{
    WifiMenu_Panel_Dtor(menu);
    return menu;
}
