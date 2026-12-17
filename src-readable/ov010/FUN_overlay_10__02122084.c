// FUN_overlay_10__02122084 - readable. matched: src/ov010/FUN_overlay_10__02122084.c
/* Dispatch one of the seven WifiMenu submenu factory functions by menu ID. */
#define OV_SELF_02122084
#include "psz_ov010.h"

void *WifiMenu_DispatchFactory(int menuId, unsigned int factoryArg)
{
    if (menuId < 7) {
        WifiMenuFactoryFn factory = g_WifiMenu_FactoryTable[menuId];
        if (factory)
            return factory(factoryArg);
    }
    return 0;
}
