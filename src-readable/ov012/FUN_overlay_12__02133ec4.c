// FUN_overlay_12__02133ec4 - readable. matched: src/ov012/FUN_overlay_12__02133ec4.c
/* Update the shop item info window to display a newly selected item and refresh its panels. */
#define OV_SELF_02133EC4
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_SetItem(const Item *item)
{
    int *cur_panel = g_CityFacC_ShopInfoWinInst;
    int handle, invalid;
    unsigned cur_key;
    const char *text;
    Draw draw;
    if (cur_panel && cur_panel[16] == 1) {
        int val_b;
        handle = cur_panel[17];
        val_b = item->id.b[0];
        if (val_b < 0 || val_b >= 4) invalid = 1;
        else invalid = 0;
        cur_key = G8ItemKey_Hash(item);
        cur_panel[85] = cur_key != G8ItemKey_Hash(cur_panel + 79);
        if (cur_panel[85]) CityFacC_ShopInfoWin_ClearSurfaces(0);
        if (invalid)
            BattleItemEntry_Clear(cur_panel + 79);
        else {
            ((Item *)(cur_panel + 79))->id = item->id;
            ((Item *)(cur_panel + 79))->data = item->data;
        }
        CityFacC_ShopInfoWin_RenderPanel(cur_panel, invalid);
        if (!invalid) {
            if (!cur_panel[86]) {
                text = ItemDesc_LookupEntry(item, 0);
                if (text) {
                    cur_panel[86] = 1;
                    TextLayer_DrawControlStr(cur_panel + 19, text, 0, 0, 2);
                }
            }
            vec16_zero(&draw);
            G10_IconApplyDefaults(&draw);
            draw.x = 0x80000;
            draw.y = 0x120000;
            draw.glyph = 0;
            SubHudSprite_Submit(&draw, handle);
        }
        CityFacC_ShopInfoWin_DrawDetailText(cur_panel);
    }
}
