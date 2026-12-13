// FUN_overlay_11__0211e964 - readable. matched: src/ov011/FUN_overlay_11__0211e964.c
/* Destroy and free the soft keyboard singleton and clear its global pointer. */
#define OV_SELF_0211E964
#include "psz_ov011.h"

void CharCreate_KbDestroy(void)
{
    void *kb_obj = g_CharCreate_KbGlobals.kb_instance;
    if (kb_obj) {
        if (kb_obj) {
            CharCreate_KbDtor(kb_obj);
            psz_delete(kb_obj);
        }
        g_CharCreate_KbGlobals.kb_instance = 0;
    }
}
