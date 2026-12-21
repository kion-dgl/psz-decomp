// FUN_overlay_4__02122e50 - readable. matched: src/ov004/FUN_overlay_4__02122e50.c
/* Lazily draw selected item name/description and submit its detail badge. */
#define OV_SELF_02122E50
#include "psz_ov004.h"

void FieldHud_MagMenuDrawItemDetail(int *menu, char *record)
{
    char item_name[28];
    FieldHudPair icon_pos;
    FieldHudKey4 item_key;

    if (!menu[28]) {
        const signed char *desc_text;
        if (ItemName_FormatFull(item_name, record, 0) == 1)
            TextLayer_DrawControlStr(OV_VPTR(menu[27]), OV_PTR(signed char *, item_name), 15, 0, 2);
        item_key = OV_PTR_AT(FieldHudKey4, record, 0);
        desc_text = ItemDesc_LookupEntry(&item_key, 0);
        if (desc_text) {
            TextLayer_DrawControlStr(OV_VPTR(menu[27]), desc_text, 0, 24, 2);
            menu[28] = 1;
        }
    }
    icon_pos.x = g_FieldHud_MagMenuCoords[7];
    icon_pos.y = g_FieldHud_MagMenuCoords[8];
    ItemStatBox_DrawPrimaryBadge(ItemInfoWin_GetInstance(), record, OV_S32_AT(record, 16), &icon_pos);
    {
        FieldHudDraw sprite;
        vec16_zero(&sprite);
        sprite.h[0] = 6;
        sprite.xy[0] = 0x4000;
        sprite.xy[1] = 0x108000;
        SubHudSprite_Submit(&sprite, menu[29]);
    }
}
