// FUN_overlay_12__02133c44 - readable. matched: src/ov012/FUN_overlay_12__02133c44.c
/* Draw the item's unit price or stack count bar inside the shop item info window. */
#define OV_SELF_02133C44
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_DrawPriceBar(unsigned char *item, int dirty)
{
    int *cur_owner = g_CityFacC_ShopInfoWinInst;
    char cur_name[28];
    Draw draw;
    int cur_pos[2], cur_handle;
    int cur_flag, cur_bad;
    if (!cur_owner || cur_owner[16] != 1)
        return;
    cur_flag = OV_BOOL_TEST(dirty != 0 || cur_owner[85] != 0);
    if ((int)item[0] < 0 || (int)item[0] >= 4)
        cur_bad = 1;
    else
        cur_bad = 0;
    if (cur_bad) {
        if (cur_flag)
            TextBoxCanvas_ClearSurface(OV_CPTR(cur_owner)+ 136, 0);
        return;
    }
    cur_handle = cur_owner[17];
    if (cur_flag) {
        TextBoxCanvas_ClearSurface(OV_CPTR(cur_owner)+ 136, 0);
        if (ItemName_FormatFull(cur_name, item, 0))
            TextLayer_DrawControlStr(OV_CPTR(cur_owner)+ 136, cur_name, 0, 0, 2);
    }
    if (ItemSlot_HasQuantity(item) && !CombatItem_HasCategory(item, 4)) {
        void *font;
        int count;
        cur_pos[0] = g_CityFacC_InfoWinPricePosTable[5];
        cur_pos[1] = g_CityFacC_InfoWinPricePosTable[6];
        font = G8TextHud_GetInstance();
        count = G8Item_GetMesetaValue(item);
        HudNumber_DrawCounter(font, cur_pos, 2, 2, count, G8PopupFont_GetHandle(G8PopupFont_GetBank()), -1, 8, 0);
    }
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    draw.x = 0x80000;
    draw.y = 0x120000;
    draw.a = 2;
    SubHudSprite_Submit(&draw, cur_handle);
}
