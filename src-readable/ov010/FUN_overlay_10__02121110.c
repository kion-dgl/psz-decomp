// FUN_overlay_10__02121110 - readable. matched: src/ov010/FUN_overlay_10__02121110.c
/* Run cleanup for the active menu slot, virtually delete its menu object, and reset the pair slot. */
#define OV_SELF_02121110
#include "psz_ov010.h"

void WifiMenu_Controller_ReleaseMenu(void **slot)
{
    WifiMenuObjDestroy5 *activeMenu;

    WifiMenu_DispatchCleanup(OV_S32(slot[0]));
    activeMenu = OV_PTR(WifiMenuObjDestroy5 *, slot[1]);
    if (activeMenu) {
        if (activeMenu)
            activeMenu->vtable->destroy(activeMenu);
        slot[1] = 0;
    }
    G8PairSlot_Copy8(slot + 2, g_WifiMenu_EmptyPairSlot);
    slot[4] = 0;
}
