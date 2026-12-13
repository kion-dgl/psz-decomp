// FUN_overlay_10__0211f288 - readable. matched: src/ov010/FUN_overlay_10__0211f288.c
/* Backspace one character if any text is entered, otherwise queue keyboard cancellation. */
#define OV_SELF_0211F288
#include "psz_ov010.h"

int WifiMenu_Kb_CancelOrBackspace(char *kb)
{
    if (OV_S16_AT(kb, 162) > 0) {
        OV_U32_AT(kb, 164) = 1;
        OV_S16_AT(kb, 160) = 0;
        --OV_S16_AT(kb, 162);
    } else
        OV_U32_AT(kb, 164) = 3;
    return 1;
}
