// FUN_overlay_10__021202e4 - readable. matched: src/ov010/FUN_overlay_10__021202e4.c
/* Deleting destructor for the status panel's secondary interface base. */
#define OV_SELF_021202E4
#include "psz_ov010.h"

char *WifiMenu_StatusPanel_FreeInterface(char *iface)
{
    psz_delete(iface);
    return iface;
}
