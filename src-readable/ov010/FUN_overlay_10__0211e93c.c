// FUN_overlay_10__0211e93c - readable. matched: src/ov010/FUN_overlay_10__0211e93c.c
/* Allocate and construct the global software-keyboard singleton if not already created. */
#define OV_SELF_0211E93C
#include "psz_ov010.h"

void WifiMenu_Kb_CreateSingleton(const void *kbConfig)
{
    if (!g_WifiMenu_KbGlobals.instance) {
        void *kbObj = psz_new(260);
        if (kbObj)
            kbObj = WifiMenu_Kb_Ctor(kbObj, kbConfig);
        g_WifiMenu_KbGlobals.instance = kbObj;
    }
}
