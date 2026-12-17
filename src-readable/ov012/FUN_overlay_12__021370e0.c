// FUN_overlay_12__021370e0 - readable. matched: src/ov012/FUN_overlay_12__021370e0.c
/* Render page 1 of the extended item panel: the 5 elemental resistance attributes. */
#define OV_SELF_021370E0
#include "psz_ov012_c.h"

void CityFacC_ItemStat_DrawPage1Resists(char *ctx)
{
    Draw sprite; void *renderer; int y; int i;
    vec16_zero(&sprite); G10_IconApplyDefaults(&sprite); renderer = G8TextHud_GetInstance();
    for (i = 0; i < 5; i++) {
        const Row *row_ptr = &g_CityFacC_ResistRowTable[i];
        y = i * 2;
        sprite.glyph = row_ptr->glyph; sprite.x = 0xb0000; sprite.y = y * 0xc000 + 1028096;
        SubHudSprite_Submit(&sprite, *OV012C_S32PTR((ctx + 72)));
        y = (y + 1) * 0xc000;
        QuestHud_SpawnToast(renderer, row_ptr->x, y + 1028096, 2, 2, 0, 0);
        if (row_ptr->percent) G9UiIcon_DrawAt(2, 0xf0000, y + 1028096, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
    }
}
