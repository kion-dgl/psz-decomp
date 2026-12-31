// FUN_overlay_4__0212b780 - readable. matched: src/ov004/FUN_overlay_4__0212b780.c
/* Render the target HUD banner icon and text for the current target display mode. */
#define OV_SELF_0212B780
#include "psz_ov004.h"

int FieldHud_TargetHudDrawModeBanner(char *self) {
    switch (OV_S32_AT(self, 24)) {
    case 3:
        G9UiIcon_DrawAt(47, 0xe000, 0x136000, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
        if (OV_S32_AT(self, 4) == 0) {
            TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 0), 0);
            TextLayer_DrawWideStr(OV_VPTR_AT(self, 0), OV_PTR(unsigned short *, self + 28), 23, 0, 2);
            TextLayer_DispatchStr(OV_VPTR_AT(self, 0), self + 48, 23, 11, 2);
            OV_S32_AT(self, 4) = 1;
        }
        return 1;
    case 4:
        G9UiIcon_DrawAt(46, 0xe000, 0x136000, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
        if (OV_S32_AT(self, 4) == 0) {
            TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 0), 0);
            TextLayer_DrawWideStr(OV_VPTR_AT(self, 0), OV_PTR(unsigned short *, self + 28), 23, 0, 2);
            TextLayer_DispatchStr(OV_VPTR_AT(self, 0), self + 48, 23, 11, 2);
            OV_S32_AT(self, 4) = 1;
        }
        return 1;
    case 0:
    default:
        if (OV_S32_AT(self, 12) == 5) {
            TextBoxCanvas_ClearSurface(OV_VPTR_AT(self, 0), 0);
            OV_S32_AT(self, 4) = 0;
        }
        return 0;
    }
}
