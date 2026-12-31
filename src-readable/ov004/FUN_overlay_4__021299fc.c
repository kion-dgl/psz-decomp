// FUN_overlay_4__021299fc - readable. matched: src/ov004/FUN_overlay_4__021299fc.c
/* Draw an alternating buff/debuff arrow badge at the specified party bar slot. */
#define OV_SELF_021299FC
#include "psz_ov004.h"

void FieldHud_BadgeDrawBuffDebuff(int *self, int pos, int *values)
{
    FieldHudPos6 points;
    FieldHudDraw draw;
    int choice, sign;

    if (!FieldHud_BadgeIsSlotInvalid(self, pos)) {
        int *slots = self + 12;
        slots[pos] = FieldHud_BadgeStepAlternate(self, pos, values);
        if (slots[pos] != -1) {
            points = g_FieldHud_BuffBadgePos;
            choice = *(int *)(OV_CPTR(self) + pos * 4 + 48);
            sign = FieldHud_BadgeGetStatSign(self, values[choice]);
            if (choice > -1) {
                vec16_zero(&draw);
                draw.h[0] = FieldHud_BadgeGetBuffGlyph(self, pos, choice, sign);
                G8Minimap_CopyBasePos(draw.xy, points.xy[pos]);
                SubHudSprite_Submit(&draw, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
            }
        }
    }
}
