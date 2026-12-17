// FUN_overlay_4__021244e8 - readable. matched: src/ov004/FUN_overlay_4__021244e8.c
/* Draw the equip menu header banner positioned for the current menu state. */
#define OV_SELF_021244E8
#include "psz_ov004.h"

void FieldHud_EquipMenuDrawSubHeader(int *p)
{
    int t[4];
    if (p[52]==4||((unsigned int)(p[52]-5)<=1&&p[53]==4)) {
        vec16_zero(t);
        OV_S16_AT(t, 0)=4;
        t[2]=0x33000;
        t[3]=0xe8000;
        SubHudSprite_Submit(t, p[0]);
    }
}
