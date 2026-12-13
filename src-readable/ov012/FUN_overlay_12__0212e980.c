// FUN_overlay_12__0212e980 - readable. matched: src/ov012/FUN_overlay_12__0212e980.c
/* Draw cleared quest names for the selected category and update the detail card. */
#define OV_SELF_0212E980
#include "psz_ov012_b.h"

void CityFacB_QuestCatalog_DrawQuestNames(Self12 *self) {
    int category = self->cats[self->cat_idx];
    Entry *list = 0;
    int kind = 0;
    int id;
    int count = self->count;
    switch (category) {
    case 0:
    case 1:
    case 2:
        list = OV_PTR(Entry *, (OV_CPTR(self) + 100 + category * 0x38));
        kind = 1;
        break;
    case 3:
        list = OV_PTR(Entry *, (OV_CPTR(self) + 268));
        kind = 2;
        break;
    case 4:
        list = OV_PTR(Entry *, (OV_CPTR(self) + 388));
        kind = 2;
        break;
    }
    if (list == 0 || count <= 0) {
        if (self->dirty) {
            self->dirty = 0;
            CityFacB_TextMgr_ClearMain();
            CityFacB_CatalogUi_DrawCenteredNotice(CityFacB_CatalogMgr_LookupMsg(0, 16), 2);
        }
    } else {
        if (self->dirty) {
            int index, row;
            self->dirty = 0;
            CityFacB_TextMgr_ClearMain();
            index = self->scroll_idx;
            for (row = 0; row < 5 && index < count; row++, index++) {
                signed char *def;
                id = list[index].id;
                def = G8MissionDB_FindRow(CombatAudio_GetMgr(), id, kind);
                if (def)
                    CityFacB_TextMgr_DrawMainControlStr(QuestManager_GetQuestText(CombatAudio_GetMgr(), id, kind, 0, def[50]), 51, row * 16 + 69, 2);
            }
        }
        CityFacB_QuestPreview_DrawDetail(self->widget, list[self->sel_idx].id, kind);
    }
}
