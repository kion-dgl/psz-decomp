// FUN_overlay_18__02120fc8 - readable. matched: src/ov018/FUN_overlay_18__02120fc8.c
/* Allocate and construct the soft keyboard singleton when not already initialized. */
#define OV_SELF_02120FC8
#include "psz_ov018.h"

void WirelessMenu_KbCreate(const void *config)
{
    if (!g_WirelessMenu_KbGlobals.instance) {
        void *kb = psz_new(260);
        if (kb)
            kb = WirelessMenu_KbCtor(kb, config);
        g_WirelessMenu_KbGlobals.instance = kb;
    }
}
