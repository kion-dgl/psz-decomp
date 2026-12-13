// FUN_overlay_10__02121b04 - readable. matched: src/ov010/FUN_overlay_10__02121b04.c
/* Destroy the global sub-screen profile info-card singleton via its vtable and clear its slot. */
#define OV_SELF_02121B04
#include "psz_ov010.h"

void WifiMenu_InfoCard_Destroy(void)
{
    WifiMenuObjDestroy2 *card = OV_PTR(WifiMenuObjDestroy2 *, g_WifiMenu_InfoCard);

    if (card) {
        if (card) {
            if (card)
                card->vtable->destroy(card);
            g_WifiMenu_InfoCard = 0;
        }
    }
}
