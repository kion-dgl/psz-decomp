// FUN_overlay_10__02120244 - readable. matched: src/ov010/FUN_overlay_10__02120244.c
/* Non-deleting destructor for the status panel. */
#define OV_SELF_02120244
#include "psz_ov010.h"

char *WifiMenu_StatusPanel_Dtor(char *panel)
{
    WifiMenu_Panel_Dtor(panel);
    return panel;
}
