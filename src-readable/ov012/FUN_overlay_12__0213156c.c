// FUN_overlay_12__0213156c - readable. matched: src/ov012/FUN_overlay_12__0213156c.c
/* Render the unclaimed title-reward rows, reward names, cursor, and scroll bar. */
#define OV_SELF_0213156C
#include "psz_ov012_c.h"

void CityFacC_TitleReward_Render(int *self)
{
    Draw draw;
    unsigned cur_ok = (g_CityFacC_FocusedTaskId == self[2]);
    if (!cur_ok) return;
    CityFacC_SpriteMgr_ApplyCommonCells();
    CityFacC_ScrollBar_DrawTop(self + 119);
    (OV012C_VOL_PTR(Draw, &draw))->a = 0;
    (OV012C_VOL_PTR(Draw, &draw))->b = 0;
    (OV012C_VOL_PTR(Draw, &draw))->c = 0;
    (OV012C_VOL_PTR(Draw, &draw))->a = 0;
    (OV012C_VOL_PTR(Draw, &draw))->b = 0;
    (OV012C_VOL_PTR(Draw, &draw))->c = 0;
    (OV012C_VOL_PTR(Draw, &draw))->x = 0;
    (OV012C_VOL_PTR(Draw, &draw))->y = 0;
    draw.x = 0;
    draw.y = 0x5000;
    draw.a = 6;
    SubHudSprite_Submit(&draw, CityFacC_SpriteMgr_GetHandle(4));
    if (self[17] > 0) {
        draw.x = 0x6000;
        draw.y = (26u * ((unsigned)self[121] - (unsigned)self[122]) + 66u) << 12;
        draw.a = 17;
        SubHudSprite_Submit(&draw, CityFacC_SpriteMgr_GetHandle(4));
        if (self[123]) {
            int index, row;
            self[123] = 0;
            CityFacC_TextCanvas_Clear();
            index = self[122];
            row = 0;
            while (row < 3 && index < self[17]) {
                CityFacC_TextCanvas_DrawControlStr(CityFacC_CatalogText_Lookup(6, self[index + 18]), 30, 26 * row + 76, 2);
                row++;
                index++;
            }
        }
    } else if (self[123]) {
        self[123] = 0;
        CityFacC_TextCanvas_Clear();
        CityFacC_TextCanvas_DrawCentered(CityFacC_CatalogText_Lookup(0, 20), 2);
    }
}
