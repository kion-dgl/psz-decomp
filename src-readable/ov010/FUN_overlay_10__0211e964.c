// FUN_overlay_10__0211e964 - readable. matched: src/ov010/FUN_overlay_10__0211e964.c
/* Destroy and free the global software-keyboard singleton and clear its slot. */
#define OV_SELF_0211E964
#include "psz_ov010.h"

void WifiMenu_Kb_DestroySingleton(void)
{
    void *kbObj = g_WifiMenu_KbGlobals.instance;

    if (kbObj) {
        if (kbObj) {
            WifiMenu_Kb_Dtor(kbObj);
            psz_delete(kbObj);
        }
        g_WifiMenu_KbGlobals.instance = 0;
    }
}
