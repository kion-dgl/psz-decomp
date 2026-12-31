// FUN_overlay_4__02122b48 - readable. matched: src/ov004/FUN_overlay_4__02122b48.c
/* Draw the Mag menu scrollbar and secondary cursor when the active list is non-empty. */
#define OV_SELF_02122B48
#include "psz_ov004.h"

typedef struct {
    int pad_head[8];
    int total_count;
    int tab_counts[8];
    int tab_scrolls[5];
    int scroll_top;
    int active_tab;
    int pad_mid[5];
    unsigned int tex_handle;
} FieldHudMagMenuRowView;

void FieldHud_MagMenuDrawRowCursor(FieldHudMagMenuRowView *menu, int selected, int first, int mode)
{
    FieldHudDraw sprite;
    int has_rows;

    if (mode) {
        int tab_idx = menu->active_tab;
        FieldHud_MagMenuDrawScrollbar(menu, menu->tab_scrolls[tab_idx], menu->tab_counts[tab_idx]);
    } else
        FieldHud_MagMenuDrawScrollbar(menu, menu->scroll_top, menu->total_count);
    has_rows = 0;
    if (mode) {
        if (menu->tab_counts[menu->active_tab] > 0)
            has_rows = 1;
    } else {
        if (menu->total_count > 0)
            has_rows = 1;
    }
    if (has_rows == 1) {
        vec16_zero(&sprite);
        sprite.h[0] = 0;
        sprite.xy[0] = 5 << 12;
        sprite.xy[1] = ((selected - first) * 13 + 250) << 12;
        SubHudSprite_Submit(&sprite, menu->tex_handle);
    }
    if (mode)
        FieldHud_MagMenuDrawTabs(menu, mode);
}
