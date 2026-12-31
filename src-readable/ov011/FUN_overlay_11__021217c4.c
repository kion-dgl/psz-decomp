// FUN_overlay_11__021217c4 - readable. matched: src/ov011/FUN_overlay_11__021217c4.c
/* Render customization arrows, row icons, and refreshed fraction labels (current/total) for each option. */
#define OV_SELF_021217C4
#include "psz_ov011.h"

void CharCreate_CustomizeRender(CharCreateCustomizePanel *panel, void *draft)
{
    CharCreateRowLabel label_buf;
    CharCreateRowLabel pattern;
    int row_idx;

    CharCreate_CustomizeDrawArrows(panel);
    CharCreate_CustomizeDrawLabels(panel, draft);
    if (!panel->text_dirty)
        return;
    TextBoxCanvas_ClearSurface(panel->text_canvas, 0);
    for (row_idx = 0, pattern = g_CharCreate_RowLabelPattern; row_idx < panel->visible_row_count; row_idx++) {
        unsigned int cur_val = CharCreate_RowListGetRow(&panel->rows, row_idx)->value;
        if (row_idx == 4 && cur_val > 7u) {
            void *mute_str = MsgTableMgr_LookupEntry(0, 2, 1);
            TextLayer_DrawControlStr(panel->text_canvas, mute_str, 15, 24 * row_idx, 1);
        } else {
            label_buf = pattern;
            label_buf.glyphs[0] += cur_val + 1u;
            label_buf.glyphs[2] += g_CharCreate_RowOptionCounts[row_idx] + 1u;
            TextLayer_DrawWideStr(panel->text_canvas, &label_buf, 15, 24 * row_idx, 1);
        }
    }
    panel->text_dirty = 0;
}
