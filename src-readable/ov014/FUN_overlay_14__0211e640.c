// FUN_overlay_14__0211e640 - readable. matched: src/ov014/FUN_overlay_14__0211e640.c
/* Allocate and construct the soft keyboard singleton if it does not yet exist. */
#define OV_SELF_0211E640
#include "psz_ov014.h"

void MainMenu_KbCreate(const void *descriptor)
{
    if (!g_MainMenu_KbGlobals.kb_instance) {
        void *kb_mem = psz_new(260);
        if (kb_mem)
            kb_mem = MainMenu_KbCtor(kb_mem, descriptor);
        g_MainMenu_KbGlobals.kb_instance = kb_mem;
    }
}
