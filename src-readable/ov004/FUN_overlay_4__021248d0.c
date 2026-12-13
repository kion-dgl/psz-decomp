// FUN_overlay_4__021248d0 - readable. matched: src/ov004/FUN_overlay_4__021248d0.c
/* Lazily draw the selected equip candidate's name/description and item badge. */
#define OV_SELF_021248D0
#include "psz_ov004.h"

void FieldHud_EquipMenuDrawDetailView(int *menu)
{
    FieldHudDraw sprite;
    char item_name[28];
    FieldHudKey4 item_key;
    const signed char *desc_text;

    vec16_zero(&sprite);
    if (menu[51] == 1) {
        menu[51] = 0;
        item_name[0] = 0;
        if (ItemName_FormatFull(item_name, g_FieldHud_EquipSelectedItem, 0) == 1)
            TextLayer_DrawControlStr(OV_VPTR(menu[50]), item_name, 15, 0, 2);
        else
            menu[51] = 1;
        item_key = OV_PTR_AT(FieldHudKey4, g_FieldHud_EquipSelectedItem, 0);
        desc_text = ItemDesc_LookupEntry(&item_key, 0);
        if (desc_text)
            TextLayer_DrawControlStr(OV_VPTR(menu[50]), desc_text, 0, 28, 2);
        else
            menu[51] = 1;
    }
    ItemStatBox_DrawPrimaryBadge(ItemInfoWin_GetInstance(), g_FieldHud_EquipSelectedItem, g_FieldHud_EquipSelectedBagIdx[0], OV_VPTR(&g_FieldHud_EquipBadgeOrigin));
    sprite.h[0] = 5;
    G8Minimap_CopyBasePos(sprite.xy, g_FieldHud_EquipDetailOrigin);
    SubHudSprite_Submit(&sprite, menu[0]);
}
