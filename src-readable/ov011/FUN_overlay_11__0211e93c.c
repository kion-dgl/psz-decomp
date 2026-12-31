// FUN_overlay_11__0211e93c - readable. matched: src/ov011/FUN_overlay_11__0211e93c.c
/* Allocate and construct the soft keyboard singleton if it does not yet exist. */
#define OV_SELF_0211E93C
#include "psz_ov011.h"

void CharCreate_KbCreate(const void *descriptor)
{
    if (!g_CharCreate_KbGlobals.kb_instance) {
        void *kb_mem = psz_new(260);
        if (kb_mem)
            kb_mem = CharCreate_KbCtor(kb_mem, descriptor);
        g_CharCreate_KbGlobals.kb_instance = kb_mem;
    }
}
