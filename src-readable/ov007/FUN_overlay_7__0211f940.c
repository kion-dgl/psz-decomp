// FUN_overlay_7__0211f940 - readable. matched: src/ov007/FUN_overlay_7__0211f940.c
/* Emit a return-to-list event from root state or queue a return to root from confirmation prompts. */
#define OV_SELF_0211F940
#include "psz_ov007.h"

int ResultScreen_ActionMenuOnCancel(unsigned int *menu, unsigned short *event_out)
{
    if (menu[39] == 0) {
        event_out[0] = 5;
        event_out[1] = 0;
        OV_U32_AT(event_out, 4) = menu[38];
    } else
        menu[41] = 0;
    return 1;
}
