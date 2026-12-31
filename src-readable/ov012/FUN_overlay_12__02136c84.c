// FUN_overlay_12__02136c84 - readable. matched: src/ov012/FUN_overlay_12__02136c84.c
/* Draw the multi-page indicator dots and R-button prompt on the extended item stat panel. */
#define OV_SELF_02136C84
#include "psz_ov012_c.h"

void CityFacC_ItemStat_DrawPageTabs(char *ctx)
{
    Draw sprite;
    int cur_xy[2];
    Pair a, b;
    int selected, handle;
    void *cur_renderer;
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    sprite.y = 0xeb000;
    cur_renderer = G8TextHud_GetInstance();
    handle = G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank());
    selected = OV_BOOL_TEST(InputPad_TestHeldMask(512));
    a = g_CityFacC_ItemStatTabPosTable.a;
    sprite.glyph = 83;
    sprite.x = a.v[selected];
    SubHudSprite_Submit(&sprite, handle);
    selected = OV_BOOL_TEST(InputPad_TestHeldMask(256));
    b = g_CityFacC_ItemStatTabPosTable.b;
    sprite.glyph = 82;
    sprite.x = b.v[selected];
    SubHudSprite_Submit(&sprite, handle);
    sprite.glyph = 43;
    sprite.x = 0xba000;
    SubHudSprite_Submit(&sprite, *OV012C_S32PTR((ctx + 72)));
    cur_xy[0] = 0xc9000;
    cur_xy[1] = 0xec000;
    HudNumber_DrawCounter(cur_renderer, cur_xy, 0, 1, *OV012C_S32PTR((ctx + 356))+ 1, -1, -1, 8, 0);
    sprite.glyph = 10;
    sprite.x = 0xd1000;
    sprite.y = 0xec000;
    SubHudSprite_Submit(&sprite, handle);
    cur_xy[0] = 0xd9000;
    HudNumber_DrawCounter(cur_renderer, cur_xy, 0, 1, CityFacC_ItemStat_GetPageCount(ctx), -1, -1, 8, 0);
    sprite.glyph = 44;
    sprite.x = 0xe2000;
    sprite.y = 0xeb000;
    SubHudSprite_Submit(&sprite, *OV012C_S32PTR((ctx + 72)));
}
