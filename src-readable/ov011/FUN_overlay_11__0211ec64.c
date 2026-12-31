// FUN_overlay_11__0211ec64 - readable. matched: src/ov011/FUN_overlay_11__0211ec64.c
/* Return the soft keyboard singleton, lazily creating it with default mode 0 if absent. */
#define OV_SELF_0211EC64
#include "psz_ov011.h"

void *CharCreate_KbGetInstance(void)
{
    if (!g_CharCreate_KbGlobals.kb_instance) {
        int default_cfg[2];
        default_cfg[0] = 0;
        default_cfg[1] = -1;
        CharCreate_KbCreate(default_cfg);
    }
    return g_CharCreate_KbGlobals.kb_instance;
}
