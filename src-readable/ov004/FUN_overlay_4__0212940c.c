// FUN_overlay_4__0212940c - readable. matched: src/ov004/FUN_overlay_4__0212940c.c
/* Lock local player input, lazily allocate the save menu BG layer, and start async load. */
#define OV_SELF_0212940C
#include "psz_ov004.h"

void FieldHud_SaveMenuOpenBg(void)
{
    unsigned char *player = g_FieldHud_LocalPlayerPtr;
    void *bg_layer;

    if (player)
        OV_U32_AT(player, 592) |= 1;
    g_FieldHud_SaveMenuGlobal.state = 0;
    if (!g_FieldHud_SaveMenuGlobal.bg_layer) {
        bg_layer = psz_new(4);
        if (bg_layer)
            bg_layer = G2dBgLayer_Ctor(bg_layer);
        g_FieldHud_SaveMenuGlobal.bg_layer = bg_layer;
    }
    G2dBgLayer_ClearVramIfReady(g_FieldHud_SaveMenuGlobal.bg_layer);
    G2dBgLayer_LoadAsync(g_FieldHud_SaveMenuGlobal.bg_layer, g_FieldHud_SaveBgPath, 7, 3, 5);
}
