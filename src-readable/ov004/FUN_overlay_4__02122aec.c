// FUN_overlay_4__02122aec - readable. matched: src/ov004/FUN_overlay_4__02122aec.c
/* Draw the Mag menu scrollbar and the primary row selection highlight. */
#define OV_SELF_02122AEC
#include "psz_ov004.h"

typedef struct {
    int pad_head[8];
    int total_count;
    int tab_counts[8];
    int tab_scrolls[4];
    int sel_index;
    int scroll_top;
    int active_tab;
    int pad_mid[5];
    unsigned int tex_handle;
} FieldHudMagMenuCursorView;

void FieldHud_MagMenuDrawCursor(FieldHudMagMenuCursorView *menu, int mode)
{
    FieldHudDraw sprite;
    unsigned int delta;

    if (mode) {
        int tab_idx = menu->active_tab;
        FieldHud_MagMenuDrawScrollbar(menu, menu->tab_scrolls[tab_idx], menu->tab_counts[tab_idx]);
    } else
        FieldHud_MagMenuDrawScrollbar(menu, menu->scroll_top, menu->total_count);
    delta = OV_U32(menu->sel_index) - menu->scroll_top;
    vec16_zero(&sprite);
    sprite.h[0] = 1;
    sprite.xy[0] = 0x5000;
    sprite.xy[1] = (13 * delta + 250) << 12;
    SubHudSprite_Submit(&sprite, menu->tex_handle);
    if (mode)
        FieldHud_MagMenuDrawTabs(menu, mode);
}
