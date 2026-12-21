// FUN_overlay_12__0211f9f8 - readable. matched: src/ov012/FUN_overlay_12__0211f9f8.c
/* Populate difficulty selection rows and lock-status badges for the quest list. */
#define OV_SELF_0211F9F8
#define OV012A_V_CITYFACA_QUESTROWSETCONTENT_1
#include "psz_ov012_a.h"

void CityFacA_QuestListPopulateDiffRows(CityFacA_Self_0211F9F8 *self, int count)
{
    int added = 0;
    CityFacA_Seven_0211F9F8 labels = g_CityFacA_DiffRowColors;
    CityFacA_Three_0211F9F8 difficulties = g_CityFacA_DiffRowBasePos;
    int row;
    int index;
    for (row = 0; row < self->field_10; row++) {
        CityFacA_Pair_0211F9F8 pos;
        pos.x = row * (20 << 12) + (7 << 12);
        pos.y = row * (17 << 12) + (29 << 12);
        CityFacA_QuestRowSetContent(&self->items[row], 0, g_CityFacA_DiffStarGlyphStr, row, pos, 0);
        CityFacA_OverlayText_DrawLine(CityFacA_GuildLookupMessage(0, labels.v[self->field_14]), 20 * row + 11, 17 * row + 32, 2);
    }
    for (index = self->field_10; index < count + self->field_10; index++) {
        CityFacA_Pair_0211F9F8 pos;
        const char *text;
        pos.x = self->field_10 * (20 << 12) + (7 << 12);
        pos.y = index * (17 << 12) + (29 << 12);
        text = CityFacA_GuildLookupMessage(0, difficulties.v[index - self->field_10]);
        CityFacA_QuestRowSetContent(&self->items[index], 0, text, index, pos, 1);
        added++;
    }
    index = added - 1 + self->field_10;
    for (row = self->field_10; row < count + self->field_10; row++) {
        CityFacA_OverlayText_DrawLine(self->items[index].text, 20 * self->field_10 + 11, 17 * row + 32, 2);
        self->map[row - self->field_10] = index - self->field_10;
        index--;
    }
    self->field_4 = count + self->field_10;
}
