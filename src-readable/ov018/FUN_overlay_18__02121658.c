// FUN_overlay_18__02121658 - readable. matched: src/ov018/FUN_overlay_18__02121658.c
/* Commit any pending character input or close action, render the keyboard, and return active state. */
#define OV_SELF_02121658
#include "psz_ov018.h"

int WirelessMenu_KbUpdate(char *kb)
{
    if (OV018_IS_ZERO_ENUM(OV_U32_AT(kb, 168))) {
        switch (OV_U32_AT(kb, 164)) {
        case 1: {
            int is_wide = 0;
            if (WIRELESSMENU_KB_IS_WIDE(OV_U32_AT(kb, 0)))
                is_wide = 1;
            if (is_wide == 0) {
                int caret_idx = OV_S16_AT(kb, 162);
                if (caret_idx >= 0 && caret_idx < OV_S32_AT(kb, 144)) {
                    OV_PTR_AT(unsigned char *, kb, 140)[caret_idx] = OV_U8(OV_U16_AT(kb, 160));
                    if (OV_U16_AT(kb, 160))
                        OV_S16_AT(kb, 162) = OV_S16(OV_S16_AT(kb, 162) + 1);
                }
            } else {
                int caret_idx = OV_S16_AT(kb, 162);
                if (caret_idx >= 0 && caret_idx < OV_S32_AT(kb, 144)) {
                    OV_PTR_AT(unsigned short *, kb, 136)[caret_idx] = OV_U16_AT(kb, 160);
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
    WirelessMenu_KbRender(kb);
    OV_U32_AT(kb, 164) = 0;
    if (OV018_IS_ZERO_ENUM(OV_U32_AT(kb, 168)))
        return 1;
    return 0;
}
