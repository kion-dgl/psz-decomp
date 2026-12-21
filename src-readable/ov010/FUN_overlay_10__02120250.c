// FUN_overlay_10__02120250 - readable. matched: src/ov010/FUN_overlay_10__02120250.c
/* Deleting destructor for the status panel. */
#define OV_SELF_02120250
#include "psz_ov010.h"

char *WifiMenu_StatusPanel_DeletingDtor(char *panel)
{
    WifiMenu_Panel_Dtor(panel);
    psz_delete(panel);
    return panel;
}
