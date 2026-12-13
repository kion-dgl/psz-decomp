// FUN_overlay_12__0212f0f4 - readable. matched: src/ov012/FUN_overlay_12__0212f0f4.c
/* Draw Bestiary completion percentage, enemy names, and kill counts. */
#define OV_SELF_0212F0F4
#include "psz_ov012_b.h"

void CityFacB_Bestiary_DrawStatsAndList(int *self, int mode)
{
    Draw draw;
    Pair pos, base;
    char *stats;
    int id, resource, number_resource, row, index;
    CityFacB_CatalogUi_DrawPercentBadge(10, self[19], self[18], mode);
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    draw.x = 0x1d000;
    draw.a = 18;
    resource = CityFac_GfxBank_GetHandle(4);
    number_resource = CityFac_GfxBank_GetHandle(1);
    stats = PlayRecord_GetActive() + 236;
    index = self[60];
    base = *OV_PTR(const Pair *, (g_CityFacB_BestiaryCounterCoords + 7));
    for (row = 0; row < 5 && index < self[18]; row++, index++) {
        id = (OV_S16PTR((OV_CPTR(self) + 80)))[index];
        if (CityFacB_Bestiary_IsNewlyUnlocked(self, id)) {
            draw.y = (mode ? (row * 16 + 261) : (row * 16 + 69)) << 12;
            SubHudSprite_Submit(&draw, resource);
        }
        pos = base;
        pos.y = (mode ? (row * 16 + 261) : (row * 16 + 69)) << 12;
        HudNumber_DrawCounter(G8TextHud_GetInstance(), &pos, 2, 5, *OV_U16PTR((stats + 4 + id * 2)) & 0x7fff, number_resource, -1, 8, 0);
    }
    CityFacB_CatalogUi_DrawListScrollbar(self + 57, mode);
    CityFacB_CatalogUi_DrawListCursor(self + 57, mode);
    if (self[62]) {
        self[62] = 0;
        CityFacB_TextMgr_ClearMain();
        if (self[18] > 0) {
            index = self[60];
            for (row = 0; row < 5 && index < self[18]; row++, index++)
                CityFacB_TextMgr_DrawMainControlStr(CityFacB_CatalogMgr_LookupGlobalOrLocal((OV_S16PTR((OV_CPTR(self) + 80)))[index]), 51, row * 16 + 69, 2);
        } else
            CityFacB_CatalogUi_DrawCenteredNotice(CityFacB_CatalogMgr_LookupMsg(0, 17), 2);
    }
}
