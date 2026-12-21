// FUN_overlay_12__02130048 - readable. matched: src/ov012/FUN_overlay_12__02130048.c
/* Render the visible item categories, completion counts, percentages, and scroll bar. */
#define OV_SELF_02130048
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_DrawCategoryList(int *self)
{
    Draw draw;
    Pair pos, base;
    int resource, index, row;
    CityFacC_ItemCatalog_DrawHeaderTab(self);
    CityFacC_ScrollBar_Draw(self + 42, 0);
    CityFacC_ListCursor_DrawArrow(self + 42, 0);
    CityFacC_CounterBanner_Draw(13, ItemCatalog_CalcCompletionPct(PlayRecord_GetActive() + 36), 0);
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    resource = CityFacC_SpriteMgr_GetHandle(1);
    index = self[45];
    base = *(const Pair *)(OV012C_CS32PTR(g_CityFacC_ItemCatRowPosTable)+ 5);
    for (row = 0; row < 5 && index < self[19]; row++, index++) {
        int pos_y;
        pos = base;
        pos_y = (row * 16 + 69) << 12;
        pos.y = pos_y;
        HudNumber_DrawCounter(G8TextHud_GetInstance(), &pos, 2, 3, self[index + 20], resource, -1, 8, 0);
        draw.x = 0xd8000;
        draw.y = pos_y;
        draw.a = 2;
        SubHudSprite_Submit(&draw, resource);
    }
    if (self[47]) {
        self[47] = 0;
        CityFacC_TextCanvas_Clear();
        index = self[45];
        for (row = 0; row < 5 && index < self[19]; row++, index++)
            CityFacC_TextCanvas_DrawControlStr(CityFacC_CatalogText_Lookup(3, index), 51, row * 16 + 69, 2);
    }
}
