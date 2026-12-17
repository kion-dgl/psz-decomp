// FUN_overlay_9__02120670 - readable. matched: src/ov009/FUN_overlay_9__02120670.c
/* Advance filter-menu search phase, sync matched party previews, and draw filter icons, marks, and cursor. */
#define OV9_ARM_G2D_MTX
#include "psz_ov009.h"

int OptionMenu_FilterMenuDraw(unsigned int *menu)
{
    int idx;
    int grid_row;
    int grid_col;
    const OptionMenuFilterCell *active_cell = 0;

    if (menu[30] == 1) {
        if (OptionMenu_GetState() == 12)
            OptionMenu_FilterMenuSetPhase(menu, 2);
    } else if (menu[30] == 2) {
        int diff_idx = 0;
        int area_idx = 0;
        unsigned short lobby_key = 0;
        const OptionMenuZoneRecord *zone_table;
        void *hud_state;

        menu[8] = 0;
        menu[9] = 0;
        if (NetSession_GetLobbyParams(&diff_idx, &area_idx, &lobby_key)) {
            menu[8] |= (1u << diff_idx);
            menu[9] |= (1u << area_idx);
        }
        zone_table = ZoneCard_GetGlobalTable();
        hud_state = HudSys_GetGlobalState();
        if (zone_table && hud_state) {
            for (idx = 0; idx < 4; idx++) {
                if (!ZoneCard_IsEmpty(&zone_table[idx])) {
                    OptionMenuAppearance appearance;

                    PSZ_Str16_Init(&appearance.char_name);
                    PSZ_Str16_Init(&appearance.nick_name);
                    appearance.char_name = zone_table[idx].char_name;
                    appearance.nick_name = zone_table[idx].nick_name;
                    appearance.tags[0] = zone_table[idx].tags[0];
                    appearance.tags[1] = zone_table[idx].tags[1];
                    appearance.tags[2] = zone_table[idx].tags[2];
                    appearance.tags[3] = zone_table[idx].tags[3];
                    appearance.attrs[0] = zone_table[idx].attrs[0];
                    appearance.attrs[1] = zone_table[idx].attrs[1];
                    appearance.attrs[2] = zone_table[idx].attrs[2];
                    appearance.attrs[3] = zone_table[idx].attrs[3];
                    appearance.attrs[4] = zone_table[idx].attrs[4];
                    appearance.attrs[5] = zone_table[idx].attrs[5];
                    appearance.attrs[6] = zone_table[idx].attrs[6];
                    appearance.attrs[7] = zone_table[idx].attrs[7];
                    appearance.tail_flag = zone_table[idx].tail_flag;
                    LobbyPreview_SpawnMember(hud_state, idx, &appearance,
                                             ZoneCard_ResolveOrDefault(&zone_table[idx],
                                                                       idx != G8Lobby_GetCurrentSlot()));
                }
            }
        }
    }

    UiV6_PromptSpriteSetVisible(OV_OFF_PTR(menu, 24), 0);
    if (menu[30] == 1)
        UiV6_PromptSpriteSetVisible(OV_OFF_PTR(menu, 24), 2);
    else
        UiV6_PromptSpriteSetVisible(OV_OFF_PTR(menu, 24), 3);

    NNS_G2dPushMtx();
    active_cell = OptionMenu_FilterMenuGetCell(menu);

    {
        OptionMenuSpriteDraw icon;

        vec16_zero(&icon);
        G10_IconApplyDefaults(&icon);
        icon.pos_x = 0x22000;
        icon.pos_y = 0x102000;
        for (idx = 0; idx <= 2; idx++) {
            if (menu[11] & (1u << idx)) {
                icon.glyph_id = OptionMenu_FilterMenuGetDiffSpriteId(menu, idx);
                SubHudSprite_Submit(&icon, OV_VPTR(menu[5]));
            }
        }
        G10_IconApplyDefaults(&icon);
        G8Minimap_CopyBasePos(&icon.pos_x, g_OptionMenu_AreaIconBasePos);
        for (idx = 1; idx < 9; idx++) {
            if (menu[12] & (1u << idx)) {
                icon.glyph_id = OptionMenu_FilterMenuGetAreaSpriteId(menu, idx, 14);
                SubHudSprite_Submit(&icon, OV_VPTR(menu[5]));
            }
        }
        G10_IconApplyDefaults(&icon);
        icon.pos_x = 0x4d000;
        icon.pos_y = 0x12b000;
        icon.glyph_id = 7;
        SubHudSprite_Submit(&icon, OV_VPTR(menu[5]));
    }

    for (grid_row = 0; grid_row < 4; grid_row++) {
        const OptionMenuFilterCell *row_cells = g_OptionMenu_FilterCellGrid[grid_row];

        for (grid_col = 0; grid_col < 3; grid_col++) {
            int row_offset = grid_row - 1;
            int group_id = row_cells[grid_col].group;

            if (menu[11 + group_id] & (1u << row_cells[grid_col].bit)) {
                OptionMenuSpriteDraw marker;

                vec16_zero(&marker);
                G10_IconApplyDefaults(&marker);
                marker.pos_x = g_OptionMenu_FilterGroupLayouts[group_id].x + g_OptionMenu_FilterGroupLayouts[group_id].dx * grid_col;
                marker.pos_y = g_OptionMenu_FilterGroupLayouts[group_id].y + g_OptionMenu_FilterGroupLayouts[group_id].dy * row_offset;
                marker.pos_x += 0x4000;
                marker.pos_y += 0x4000;
                marker.glyph_id = (menu[8 + group_id] & (1u << row_cells[grid_col].bit)) ? 9 : 10;
                SubHudSprite_Submit(&marker, OV_VPTR(menu[5]));
            }
        }
    }

    {
        OptionMenuSpriteDraw cursor;

        vec16_zero(&cursor);
        G10_IconApplyDefaults(&cursor);
        cursor.pos_x = g_OptionMenu_FilterGroupLayouts[active_cell->group].x + g_OptionMenu_FilterGroupLayouts[active_cell->group].dx * OV_S32(menu[14]);
        {
            int step_y;

            cursor.pos_y = g_OptionMenu_FilterGroupLayouts[active_cell->group].y + 4096;
            step_y = g_OptionMenu_FilterGroupLayouts[active_cell->group].dy;
            cursor.pos_y += step_y * (OV_S32(menu[1]) - 1);
        }
        cursor.glyph_id = active_cell->group + 11;
        SubHudSprite_Submit(&cursor, OV_VPTR(menu[5]));
    }

    if (active_cell->group == 1 && (menu[12] & (1u << active_cell->bit))) {
        OptionMenuSpriteDraw detail;

        vec16_zero(&detail);
        G10_IconApplyDefaults(&detail);
        G8Minimap_CopyBasePos(&detail.pos_x, g_OptionMenu_AreaDetailPos);
        detail.glyph_id = OptionMenu_FilterMenuGetAreaSpriteId(menu, active_cell->bit, 0);
        SubHudSprite_Submit(&detail, OV_VPTR(menu[5]));
    }

    NNS_G2dPopMtx();
    return 0;
}
