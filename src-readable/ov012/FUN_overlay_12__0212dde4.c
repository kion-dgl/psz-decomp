// FUN_overlay_12__0212dde4 - readable. matched: src/ov012/FUN_overlay_12__0212dde4.c
/* Submit the Collector hub background, seven button sprites, and labels. */
#define OV_SELF_0212DDE4
#include "psz_ov012_b.h"

void CityFacB_CatalogHub_Draw(int *self) {
    if (OV012B_EBOOL(g_CityFacB_CatalogUiState == self[2])) {
        D_12 sprite;
        OV012B_DECL_VOL_PTR(D_12, vd, sprite);
        int i;
        vd->a = 0; vd->b = 0; vd->c = 0;
        vd->a = 0; vd->b = 0; vd->c = 0;
        vd->x = 0; vd->y = 0;
        vd->x = 0; vd->y = 20480;
        vd->a = 7;
        SubHudSprite_Submit(&sprite, CityFac_GfxBank_GetHandle(4));
        sprite.x = 20480;
        for (i = 0; i < 7; i++) {
            sprite.y = (17 * i + 27) << 12;
            sprite.a = OV_BOOL_TEST((i == self[17]));
            SubHudSprite_Submit(&sprite, self[25]);
        }
        if (self[26] == 0) {
            self[26] = 1;
            for (i = 0; i < 7; i++) {
                const char *text = CityFacB_CatalogMgr_LookupMsg(0, i + 4);
                CityFacB_TextMgr_DrawMainControlStr(text, 10, 17 * i + 31, 2);
            }
        }
    }
}
