// FUN_overlay_10__021217d0 - readable. matched: src/ov010/FUN_overlay_10__021217d0.c
/* Destroy the global WifiMenu controller by releasing its embedded active-menu slot. */
#define OV_SELF_021217D0
#include "psz_ov010.h"

void *WifiMenu_Controller_Dtor(char *ctrl)
{
    WifiMenu_Controller_ReleaseMenu(ctrl + 72);
    return ctrl;
}
