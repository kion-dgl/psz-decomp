// FUN_overlay_12__0213785c - readable. matched: src/ov012/FUN_overlay_12__0213785c.c
/* Draw the 2 root menu buttons or 3 sub-menu buttons with cursor highlight. */
#define OV_SELF_0213785C
#include "psz_ov012_c.h"

void CityFacC_AltShop_DrawMenuButtons(int *obj)
{
    int cur_count, idx;
    Draw sprite;
    Vec2 pos;
    if (obj[3] == 2) return;
    cur_count = 0;
    sprite.a = 0; sprite.b = 0; sprite.c = 0;
    sprite.a = 0; sprite.b = 0; sprite.c = 0;
    sprite.y = 0; sprite.x = 0;
    pos = *(Vec2 *)(g_CityFacC_AltShopBtnPosTable + 3);
    switch (obj[7]) {
    case 0: cur_count = 2; break;
    case 1: cur_count = 3; break;
    }
    {
        int pos_x = pos.x;
        for (idx = 0; idx < cur_count; idx++) {
            sprite.a = (idx == obj[5]);
            sprite.x = pos_x;
            sprite.y = pos.y + ((idx * 17) << 12);
            SubHudSprite_Submit(&sprite, obj[8]);
        }
    }
}
