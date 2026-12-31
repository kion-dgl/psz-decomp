// FUN_overlay_12__0211ef10 - readable. matched: src/ov012/FUN_overlay_12__0211ef10.c
/* Render the selected quest title, client, reward, and description text. */
#define OV_SELF_0211EF10
#define OV012A_V_PLAYRECORD_GETACTIVE_1
#define OV012A_V_TEXTLAYER_DRAWCONTROLSTR_1
#include "psz_ov012_a.h"

void CityFacA_QuestDetailCanvasDraw(int *self, int mode)
{
    CityFacA_Menu_0211EF10 *menu = (CityFacA_Menu_0211EF10 *)self[4];
    int category, selected, id, index, count, i; signed char draw_index;
    const CityFacA_Table_0211EF10 *owner; const char *rows, *row, *text;
    CityFacA_Draw_0211EF10 draw;
    if (menu && (unsigned)mode - 2u <= 1) {
        selected = menu->items[menu->idx - 1];
        category = CityFacA_QuestListGetSelectedQuestId(menu, mode);
        id = CityFacA_QuestListGetSelectedType(OV_VPTR(self[4]), mode);
        index = CityFacA_QuestListGetCursorIndex(OV_VPTR(self[4]), mode);
        if (self[3] != index) {
            const CityFacA_Table_0211EF10 *entry;
            self[3] = index;
            owner = (const CityFacA_Table_0211EF10 *)QuestManager_GetActiveTable(CombatAudio_GetMgr());
            if (!owner) return;
            entry = &owner[category];
            rows = entry->rows;
            {
                int found = -1;
                if (rows) {
                    int j;
                    for (j = 0; j < entry->count; j++) {
                        if (*(const int *)(rows + 56 * j + 36) == id) {
                            found = j;
                            break;
                        }
                    }
                }
                if (!rows || found == -1) return;
                row = rows + 56 * found;
            }
            text = QuestManager_GetQuestText(CombatAudio_GetMgr(), id, category, 1, *OV_PTR(const signed char *, row + 51));
            TextBoxCanvas_ClearSurface(self + 7, 0);
            TextLayer_DrawControlStr(self + 7, text, 95, 66, 2);
            OV012A_DEREF_S16(OV_CPTR(self) + 22) = *OV_PTR(const signed char *, row + 52) - 1;
            OV012A_DEREF_S16(OV_CPTR(self) + 20) = G8MissionRow_GetReward(row, selected)[9] - 1;
            text = QuestManager_GetQuestText(CombatAudio_GetMgr(), *(const int *)(row + 36), category, 0, *OV_PTR(const signed char *, row + 50));
            self[6] = 70 - ((PSZ_StrNLen(text, 255) * 5u) >> 1);
            TextLayer_DrawControlStr(self + 7, text, self[6] + 95, 45, 2);
        }
        draw.glyph = 0; draw.a = 0; draw.b = 0;
        G10_IconApplyDefaults(&draw);
        draw.x = (unsigned)self[6] * 4096u + (76 << 12);
        draw.y = 237 << 12;
        category = CityFacA_QuestListGetSelectedQuestId(OV_VPTR(self[4]), mode);
        if (category == 1) {
            draw.glyph = 8;
            SubHudSprite_Submit(&draw, self[0]);
        } else if (category == 2 && !CityFacA_QuestExt_IsCompleted(OV_CPTR(PlayRecord_GetActive()) + 404, id, selected)) {
            draw.glyph = 9;
            SubHudSprite_Submit(&draw, self[0]);
        }
        for (draw_index = 0; draw_index < 3; draw_index++) {
            G10_IconApplyDefaults(&draw);
            draw.x = g_CityFacA_QuestDetailCoords[2 * draw_index];
            draw.y = g_CityFacA_QuestDetailCoords[2 * draw_index + 1];
            switch (draw_index) {
            case 0:
                draw.glyph = OV012A_DEREF_U16(OV_CPTR(self) + 22);
                SubHudSprite_Submit(&draw, self[1]);
                break;
            case 1:
                draw.glyph = OV012A_DEREF_U16(OV_CPTR(self) + 20);
                SubHudSprite_Submit(&draw, self[0]);
                break;
            case 2:
                draw.glyph = 7;
                SubHudSprite_Submit(&draw, self[0]);
                break;
            }
        }
    } else {
        self[3] = -1;
        TextBoxCanvas_ClearSurface(self + 7, 0);
    }
}
