// FUN_overlay_4__0212cc88 - readable. matched: src/ov004/FUN_overlay_4__0212cc88.c
/* Allocate and start async load of the NPC tactics menu BG layer and lock player. */
#define OV_SELF_0212CC88
#include "psz_ov004.h"

void FieldHud_OptionMenuOpenBg(void) {
    void *p = psz_new(4);
    if (p) p = G2dBgLayer_Ctor(p);
    g_FieldHud_OptionMenuGlobal.bg_layer = p;
    g_FieldHud_OptionMenuGlobal.ready = 0;
    G2dBgLayer_ClearVramIfReady(p);
    G2dBgLayer_LoadAsync(g_FieldHud_OptionMenuGlobal.bg_layer, g_FieldHud_OptionMenuBgPath, 7, 3, 5);
    if (g_FieldHud_LocalPlayerPtr) OV_U32_AT(g_FieldHud_LocalPlayerPtr, 592) |= 1;
}
