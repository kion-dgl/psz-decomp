// FUN_overlay_10__02122438 - readable. matched: src/ov010/FUN_overlay_10__02122438.c
/* Construct the global WifiMenu controller singleton and register its static destructor at exit. */
#define OV_SELF_02122438
#include "psz_ov010.h"

void WifiMenu_StaticInit(void)
{
    WifiMenu_Controller_Ctor(&g_WifiMenu_Controller);
    crt_register_atexit(&g_WifiMenu_Controller,
                        OV_PTR(WifiMenuObjCb, WifiMenu_Controller_Dtor),
                        g_WifiMenu_ControllerAtExitNode);
}
