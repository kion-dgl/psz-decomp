// FUN_overlay_18__0211ea40 - readable. matched: src/ov018/FUN_overlay_18__0211ea40.c
/* Render customization arrows, row labels, and dirty option value strings. */
#define OV_SELF_0211EA40
#include "psz_ov018.h"

void WirelessMenu_CustomizeRender(char *panel, void *profile)
{
    WirelessMenuRow4Fmt row_text, base_fmt;
    int row_idx;
    WirelessMenu_CustomizeDrawArrows(panel);
    WirelessMenu_CustomizeDrawLabels(panel, profile);
    if (!OV_S32_AT(panel, 88))
        return;
    TextBoxCanvas_ClearSurface(panel + 8, 0);
    for (row_idx = 0, base_fmt = g_WirelessMenu_CustomizeFmtTemplate;
         row_idx < OV_S32_AT(panel, 92); row_idx++) {
        unsigned int cur_val = *WirelessMenu_OptionListGet(panel + 72, row_idx);
        if (row_idx == 4 && cur_val > 7) {
            void *off_msg = MsgTableMgr_LookupEntry(0, 2, 1);
            TextLayer_DrawControlStr(panel + 8, off_msg, 15, 24 * row_idx, 1);
        } else {
            row_text = base_fmt;
            row_text.words[0] += cur_val + 1;
            row_text.words[2] += g_WirelessMenu_CustomizeRowMaxTable[row_idx] + 1;
            TextLayer_DrawWideStr(panel + 8, &row_text, 15, 24 * row_idx, 1);
        }
    }
    OV_S32_AT(panel, 88) = 0;
}
