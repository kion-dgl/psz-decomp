// FUN_overlay_12__02132b50 - readable. matched: src/ov012/FUN_overlay_12__02132b50.c
/* Draw the highlighted row selection bar behind the currently focused shop list entry. */
#define OV_SELF_02132B50
#include "psz_ov012_c.h"

void CityFacC_ShopList_DrawCursorBar(char *ctx)
{
    int handle, glyph;
    Draw sprite;
    switch (*OV012C_S32PTR((ctx + 76))) {
    case 0: glyph = 6; handle = CityFacC_SpriteMgr_GetHandle(2); break;
    case 1: glyph = 5; handle = CityFacC_SpriteMgr_GetHandle(5); break;
    default: return;
    }
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    sprite.x = 0x42000;
    sprite.y = 0x35000;
    sprite.glyph = glyph;
    SubHudSprite_Submit(&sprite, handle);
}
