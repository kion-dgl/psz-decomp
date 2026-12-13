// FUN_overlay_4__02129998 - readable. matched: src/ov004/FUN_overlay_4__02129998.c
/* Draw a status ailment icon badge at the specified party bar slot position. */
#define OV_SELF_02129998
#include "psz_ov004.h"

void FieldHud_BadgeDrawAilment(void *self, int pos, int selection)
{
    FieldHudPos6 points;
    FieldHudDraw draw;
    if (!FieldHud_BadgeIsSlotInvalid(self, pos)&&selection!=-1&&selection<6) {
        points=g_FieldHud_AilmentBadgePos;
        vec16_zero(&draw);
        draw.h[0]=FieldHud_BadgeGetAilmentGlyph(self, pos, selection);
        G8Minimap_CopyBasePos(draw.xy, points.xy[pos]);
        SubHudSprite_Submit(&draw, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
    }
}
