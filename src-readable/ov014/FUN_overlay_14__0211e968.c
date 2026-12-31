// FUN_overlay_14__0211e968 - readable. matched: src/ov014/FUN_overlay_14__0211e968.c
/* Lazily construct the soft keyboard singleton with defaults and return its pointer. */
#define OV_SELF_0211E968
#include "psz_ov014.h"

void *MainMenu_KbGetInstance(void)
{
    if (!g_MainMenu_KbGlobals.kb_instance) {
        int default_cfg[2];
        default_cfg[0] = 0;
        default_cfg[1] = -1;
        MainMenu_KbCreate(default_cfg);
    }
    return g_MainMenu_KbGlobals.kb_instance;
}
