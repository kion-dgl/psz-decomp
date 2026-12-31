// FUN_overlay_4__0212b904 - readable. matched: src/ov004/FUN_overlay_4__0212b904.c
/* Lazily allocate the touch shortcut bar singleton and store its display mode. */
#define OV_SELF_0212B904
#include "psz_ov004.h"

void FieldHud_TouchBarSetMode(int value)
{
    if (!g_FieldHud_TouchBarInst) {
        int *p=psz_new(16);
        if (p)p=FieldHud_TouchBarCtor(p);
        g_FieldHud_TouchBarInst=p;
    }
    if (g_FieldHud_TouchBarInst)g_FieldHud_TouchBarInst[0]=value;
}
