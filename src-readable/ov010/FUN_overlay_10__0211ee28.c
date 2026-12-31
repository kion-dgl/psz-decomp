// FUN_overlay_10__0211ee28 - readable. matched: src/ov010/FUN_overlay_10__0211ee28.c
/* Process pending keyboard edit/commit/cancel actions, render the keyboard, and return active state. */
#define OV_SELF_0211EE28
#include "psz_ov010.h"

int WifiMenu_Kb_Update(char *kb)
{
    if (OV10_ENUM_TEST(OV_U32_AT(kb, 168)) == 0) {
        switch (OV_U32_AT(kb, 164)) {
        case 1: {
            int isWide = 0;
            if (OV_U32_AT(kb, 0) <= 3 && ((1U << OV_U32_AT(kb, 0)) & 11))
                isWide = 1;
            if (isWide == 0) {
                int pos = OV_S16_AT(kb, 162);
                if (pos >= 0 && pos < OV_S32_AT(kb, 144)) {
                    OV_PTR_AT(unsigned char *, kb, 140)[pos] = OV_U8(OV_U16_AT(kb, 160));
                    if (OV_U16_AT(kb, 160))
                        OV_S16_AT(kb, 162) = OV_S16(OV_S16_AT(kb, 162) + 1);
                }
            } else {
                int pos = OV_S16_AT(kb, 162);
                if (pos >= 0 && pos < OV_S32_AT(kb, 144)) {
                    OV_PTR_AT(unsigned short *, kb, 136)[pos] = OV_U16_AT(kb, 160);
                    if (OV_U16_AT(kb, 160))
                        OV_S16_AT(kb, 162) = OV_S16(OV_S16_AT(kb, 162) + 1);
                }
            }
            break;
        }
        case 2:
            OV_U32_AT(kb, 168) = 1;
            break;
        case 3:
            OV_U32_AT(kb, 168) = 2;
            break;
        }
    }
    WifiMenu_Kb_Render(kb);
    OV_U32_AT(kb, 164) = 0;
    if (OV10_ENUM_TEST(OV_U32_AT(kb, 168)) == 0)
        return 1;
    return 0;
}
