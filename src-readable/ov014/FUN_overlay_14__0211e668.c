// FUN_overlay_14__0211e668 - readable. matched: src/ov014/FUN_overlay_14__0211e668.c
/* Destroy and free the soft keyboard singleton and clear its global slot. */
#define OV_SELF_0211E668
#include "psz_ov014.h"

void MainMenu_KbDestroy(void)
{
    void *kb_obj = g_MainMenu_KbGlobals.kb_instance;
    if (kb_obj) {
        if (kb_obj) {
            MainMenu_KbDtor(kb_obj);
            psz_delete(kb_obj);
        }
        g_MainMenu_KbGlobals.kb_instance = 0;
    }
}
