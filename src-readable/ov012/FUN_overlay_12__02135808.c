// FUN_overlay_12__02135808 - readable. matched: src/ov012/FUN_overlay_12__02135808.c
/* Draw the two Buy/Sell menu button sprites with selection highlight. */
#define OV_SELF_02135808
#include "psz_ov012_c.h"

void CityFacC_ShopScene_DrawMenuButtons(int *obj)
{
    if (obj[3] != 2) {
        struct Draw d;
        OV012C_VOL_VAR(struct Pos, pos);
        int idx;
        int x, y;
        d.a = 0;
        d.b = 0;
        d.c = 0;
        (OV012C_VOL_PTR(struct Draw, &d))->a = 0;
        (OV012C_VOL_PTR(struct Draw, &d))->b = 0;
        (OV012C_VOL_PTR(struct Draw, &d))->c = 0;
        (OV012C_VOL_PTR(struct Draw, &d))->y = 0;
        x = (OV012C_VOL_PTR(struct Global_0213be28, &g_CityFacC_ShopMenuBtnPos))->pos.x;
        y = (OV012C_VOL_PTR(struct Global_0213be28, &g_CityFacC_ShopMenuBtnPos))->pos.y;
        (OV012C_VOL_PTR(struct Draw, &d))->x = 0;
        pos.x = x;
        pos.y = y;
        for (idx = 0; idx < 2; idx++) {
            d.a = OV_BOOL_TEST(idx == obj[5]);
            d.y = y + ((idx * 17) << 12);
            d.x = x;
            SubHudSprite_Submit(&d, obj[6]);
        }
    }
}
