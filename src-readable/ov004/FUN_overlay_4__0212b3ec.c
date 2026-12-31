// FUN_overlay_4__0212b3ec - readable. matched: src/ov004/FUN_overlay_4__0212b3ec.c
/* Refresh the targeted enemy's name, attribute icon, and status/buff badges. */
#define OV_SELF_0212B3EC
#include "psz_ov004.h"

void FieldHud_TargetHudDrawEnemyInfo(char *self, char *record)
{
    FieldHudU16x4 icons;
    int kind;
    if (!OV_S32_AT(self, 4)||OV_S32_AT(self, 112)!=OV_S32_AT(record, 20)) {
        OV_S32_AT(self, 4)=1;
        TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 0), 0);
        TextLayer_DrawControlStr(OV_VPTR_AT(self, 0), OV_PTR(signed char *, record), 0, 0, 2);
    }
    kind=OV_S32_AT(record, 24);
    if (kind>=0&&kind<=3) {
        icons=g_FieldHud_TargetEnemyAttrGlyphs;
        G9UiIcon_DrawAt(32, 0x8000, 0x13f000, OV_U32_AT(self, 8));
        G9UiIcon_DrawAt(icons.h[OV_S32_AT(record, 24)], 0x26000, 0x13f000, OV_U32_AT(self, 8));
    }
    FieldHud_BadgeDrawAilment(Overlay4Singleton_Get(), 5, OV_S32_AT(record, 28));
    FieldHud_BadgeDrawBuffDebuff(Overlay4Singleton_Get(), 5, record+32);
}
