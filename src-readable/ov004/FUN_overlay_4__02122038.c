// FUN_overlay_4__02122038 - readable. matched: src/ov004/FUN_overlay_4__02122038.c
/* Wait for fade-in completion before hiding text and entering the Mag list state. */
#define OV_SELF_02122038
#include "psz_ov004.h"

void FieldHud_MagMenuWaitFadeIn(unsigned int *p)
{
    if (!ScreenFade_IsAnyActive()) {
        FieldHud_MagMenuClearText(p);
        p[7]=p[6];
        p[6]=2;
    }
    FieldHud_MagMenuDrawFrame(p);
}
