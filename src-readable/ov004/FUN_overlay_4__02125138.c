// FUN_overlay_4__02125138 - readable. matched: src/ov004/FUN_overlay_4__02125138.c
/* Initialize the inventory text canvas, create the item info window, and start fade. */
#define OV_SELF_02125138
#include "psz_ov004.h"

void FieldHud_ItemMenuOpenPanel(unsigned char *self)
{
    if (OV_U32_AT(self, 188)&1) {
        FieldHud_ItemMenuInitTextCanvas(self);
        ItemInfoWin_Create();
        G10_PictoResetBrush();
        FieldHud_ItemMenuSetState(self, 1);
        ScreenFade_Start(2, 1, 0);
    }
}
