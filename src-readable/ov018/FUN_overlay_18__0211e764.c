// FUN_overlay_18__0211e764 - readable. matched: src/ov018/FUN_overlay_18__0211e764.c
/* Handle directional navigation and left/right option cycling on the customization panel. */
#define OV_SELF_0211E764
#include "psz_ov018.h"

int WirelessMenu_CustomizeOnMove(int *panel, void *unused_ctx, unsigned int direction)
{
    int consumed = 0;
    switch (direction) {
    case 0:
        WirelessMenu_OptionListPrevRow(panel + 18);
        consumed = 1;
        break;
    case 1:
        WirelessMenu_OptionListNextRow(panel + 18);
        consumed = 1;
        break;
    case 2:
        WirelessMenu_OptionRangePrev(WirelessMenu_OptionListGet(panel + 18, panel[18]));
        panel[21] = -2;
        if (panel[18] != 6) {
            if (panel[18] == 4)
                g_WirelessMenu_VoiceChannelIdx = 0;
            consumed = 1;
            panel[22] = 1;
        }
        break;
    case 3:
        WirelessMenu_OptionRangeNext(WirelessMenu_OptionListGet(panel + 18, panel[18]));
        panel[21] = 2;
        if (panel[18] != 6) {
            if (panel[18] == 4)
                g_WirelessMenu_VoiceChannelIdx = 0;
            consumed = 1;
            panel[22] = 1;
        }
        break;
    }
    return consumed;
}
