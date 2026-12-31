// FUN_overlay_12__02130ab8 - readable. matched: src/ov012/FUN_overlay_12__02130ab8.c
/* Render the visible play-record categories with badges and scroll bar. */
#define OV_SELF_02130AB8
#include "psz_ov012_c.h"

void CityFacC_PlayRecord_DrawCategoryList(int *self)
{
    char *cur_progress = PlayRecord_GetActive() + 604;
    Draw draw;
    int index, row;
    CityFacC_PlayRecord_DrawHeaderTab(self);
    CityFacC_ScrollBar_Draw(self + 33, 0);
    CityFacC_ListCursor_DrawArrow(self + 33, 0);
    if (self[18] <= 0) {
        if (self[37]) {
            self[37] = 0;
            CityFacC_TextCanvas_Clear();
            CityFacC_TextCanvas_DrawCentered(CityFacC_CatalogText_Lookup(0, 18), 2);
        }
    } else {
        vec16_zero(&draw);
        G10_IconApplyDefaults(&draw);
        index = self[36];
        for (row = 0; row < 5 && index < self[18]; row++, index++) {
            if ((((*OV012C_U32PTR((cur_progress + 720))& (1u << self[index + 19]))) ? E1 : E0)) {
                draw.x = 0x1d000;
                draw.y = (row * 16 + 69) << 12;
                draw.a = 18;
                SubHudSprite_Submit(&draw, CityFacC_SpriteMgr_GetHandle(4));
            }
        }
        if (self[37]) {
            self[37] = 0;
            CityFacC_TextCanvas_Clear();
            index = self[36];
            for (row = 0; row < 5 && index < self[18]; row++, index++)
                CityFacC_TextCanvas_DrawControlStr(CityFacC_CatalogText_Lookup(7, self[index + 19]), 51, row * 16 + 69, 2);
        }
    }
}
