// FUN_overlay_11__021214dc - readable. matched: src/ov011/FUN_overlay_11__021214dc.c
/* Handle D-pad navigation on the customization panel (up/down rows, left/right option values). */
#define OV_SELF_021214DC
#include "psz_ov011.h"

int CharCreate_CustomizeOnMove(CharCreateCustomizePanel *panel, void *event_unused, unsigned int dir)
{
    int changed = 0;
    switch (dir) {
    case 0:
        CharCreate_RowListMoveUp(&panel->rows);
        changed = 1;
        break;
    case 1:
        CharCreate_RowListMoveDown(&panel->rows);
        changed = 1;
        break;
    case 2:
        CharCreate_SpinnerPrev(CharCreate_RowListGetRow(&panel->rows, OV_S32(panel->rows.selected)));
        panel->arrow_anim = -2;
        if (panel->rows.selected != 6u) {
            if (panel->rows.selected == 4u)
                g_CharCreate_VoiceChannelIdx = 0;
            changed = 1;
            panel->text_dirty = 1;
        }
        break;
    case 3:
        CharCreate_SpinnerNext(CharCreate_RowListGetRow(&panel->rows, OV_S32(panel->rows.selected)));
        panel->arrow_anim = 2;
        if (panel->rows.selected != 6u) {
            if (panel->rows.selected == 4u)
                g_CharCreate_VoiceChannelIdx = 0;
            changed = 1;
            panel->text_dirty = 1;
        }
        break;
    }
    return changed;
}
