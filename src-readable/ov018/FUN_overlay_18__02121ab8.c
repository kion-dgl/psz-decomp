// FUN_overlay_18__02121ab8 - readable. matched: src/ov018/FUN_overlay_18__02121ab8.c
/* Delete the previous character on cancel if input is non-empty, otherwise request exit. */
#define OV_SELF_02121AB8
#include "psz_ov018.h"

int WirelessMenu_KbBackspaceOrCancel(char *kb)
{
    if (OV_S16_AT(kb, 162) > 0) {
        OV_U32_AT(kb, 164) = 1;
        OV_S16_AT(kb, 160) = 0;
        --OV_S16_AT(kb, 162);
    } else
        OV_U32_AT(kb, 164) = 3;
    return 1;
}
