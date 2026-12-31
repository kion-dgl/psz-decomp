// FUN_overlay_10__021218a4 - readable. matched: src/ov010/FUN_overlay_10__021218a4.c
/* Construct the 3-entry main Wifi profile menu, refresh the local info card, and draw labels. */
#define OV_SELF_021218A4
#include "psz_ov010.h"

void *WifiMenu_ProfileMenu_Ctor(int *menu, int initialSel)
{
    void *infoCard, *msgTable;
    int rowIdx;

    WifiMenu_Panel_Ctor(menu, 3);
    ShopRangeCursor_Ctor(menu + 36, 3, 1);
    menu[0] = OV_U32(g_WifiMenu_ProfileMenuVtable);
    menu[36] = OV_U32(g_WifiMenu_ProfileMenuCursorVtable);
    menu[40] = 0;
    if (initialSel >= 0 && initialSel < 3) {
        menu[38] = 3;
        menu[37] = initialSel;
    }
    infoCard = WifiMenu_InfoCard_GetInstance();
    if (infoCard)
        WifiMenu_InfoCard_ShowLocal(infoCard);
    msgTable = MsgTableMgr_GetSlot(0);
    if (msgTable) {
        for (rowIdx = 0; rowIdx < 3; rowIdx++)
            WifiMenu_Panel_DrawTitleText(menu,
                                         MsgTable_LookupPair(msgTable, 5, g_WifiMenu_ProfileMenuLabels[rowIdx]),
                                         0, rowIdx * 16);
    }
    return menu;
}
