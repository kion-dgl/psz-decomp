// FUN_overlay_10__0211f054 - readable. matched: src/ov010/FUN_overlay_10__0211f054.c
/* Select the G2D sprite handle for the active software-keyboard character-set page. */
#define OV_SELF_0211F054
#include "psz_ov010.h"

int WifiMenu_Kb_GetPageSpriteHandle(unsigned char *kb)
{
    int pageIdx;

    switch (WifiMenu_Kb_GetCurrentCharsetId(kb)) {
    case 0:
        return OV_S32_AT(kb, 236);
    case 1:
        return OV_S32_AT(kb, 248);
    case 2:
    case 4:
        pageIdx = OV_S32_AT(kb, 152);
        if (pageIdx >= 0 && pageIdx < 2) {
            if (OV_S32_AT(OV_OFF_PTR(kb, 32), 24 * pageIdx) != 1)
                return OV_S32_AT(kb, 240);
            return OV_S32_AT(kb, 248);
        }
        return -1;
    case 3:
        return OV_S32_AT(kb, 244);
    case 5:
        return OV_S32_AT(kb, 244);
    }
    return -1;
}
