// FUN_overlay_18__02121884 - readable. matched: src/ov018/FUN_overlay_18__02121884.c
/* Return the loaded sprite bank handle matching the active keyboard layout and shift state. */
#define OV_SELF_02121884
#include "psz_ov018.h"

int WirelessMenu_KbGetActiveSprite(unsigned char *kb)
{
    int page_slot;
    switch (WirelessMenu_KbGetLayoutId(kb)) {
    case 0:
        return OV_S32_AT(kb, 236);
    case 1:
        return OV_S32_AT(kb, 248);
    case 2:
    case 4:
        page_slot = OV_S32_AT(kb, 152);
        if (page_slot >= 0 && page_slot < 2) {
            if (OV_S32_AT(OV_OFF_PTR(kb, 32), 24 * page_slot) != 1)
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
