// FUN_overlay_10__02121ae0 - readable. matched: src/ov010/FUN_overlay_10__02121ae0.c
/* Allocate and construct the global sub-screen profile info-card singleton if absent. */
#define OV_SELF_02121AE0
#include "psz_ov010.h"

void WifiMenu_InfoCard_Create(void)
{
    if (!g_WifiMenu_InfoCard) {
        void *card = psz_new(136);
        if (card)
            card = WifiMenu_InfoCard_Ctor(card);
        g_WifiMenu_InfoCard = card;
    }
}
