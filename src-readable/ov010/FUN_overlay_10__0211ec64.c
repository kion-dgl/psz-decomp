// FUN_overlay_10__0211ec64 - readable. matched: src/ov010/FUN_overlay_10__0211ec64.c
/* Return the global software-keyboard singleton, lazily creating it with defaults if needed. */
#define OV_SELF_0211EC64
#include "psz_ov010.h"

void *WifiMenu_Kb_GetOrCreate(void)
{
    if (!g_WifiMenu_KbGlobals.instance) {
        int defaultCfg[2];
        defaultCfg[0] = 0;
        defaultCfg[1] = -1;
        WifiMenu_Kb_CreateSingleton(defaultCfg);
    }
    return g_WifiMenu_KbGlobals.instance;
}
