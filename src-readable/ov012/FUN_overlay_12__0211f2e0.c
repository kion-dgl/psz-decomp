// FUN_overlay_12__0211f2e0 - readable. matched: src/ov012/FUN_overlay_12__0211f2e0.c
/* Switch the active guild counter menu page and populate its rows. */
#define OV_SELF_0211F2E0
#include "psz_ov012_a.h"

void CityFacA_QuestListSetPage(CityFacA_Menu_0211F2E0 *self, int mode)
{
    int i, skip, last, label;
    void *child, *owner;
    for (i = 0; i < 8; i++) CityFacA_QuestRowItemClear(&self->slots[i]);
    self->field_1 = 0;
    CityFacA_OverlayText_Clear();
    self->field_3 = 0;
    self->field_7 = 0;
    owner = QuestManager_GetActiveTable(CombatAudio_GetMgr());
    if (!owner) return;
    skip = 0;
    switch (mode) {
    case 0:
        CityFacA_QuestListFillPartySummary(self, owner);
        CityFacA_QuestListBuildCategories(self);
        self->field_3 = self->saved_sel;
        break;
    case 1:
        for (i = 0; i < 3; i++) if (!CityFacA_QuestIsDifficultyUnlocked(self, i)) break;
        CityFacA_QuestListPopulateDiffRows(self, i);
        break;
    case 2: CityFacA_QuestListRefreshWindow(self); break;
    case 3: CityFacA_QuestListInitViewport(self); break;
    case 4: CityFacA_QuestExt_CreatePreview(); skip = 1; break;
    case 5:
        child = psz_new(20);
        if (child) child = CityFacA_NpcMenuCtor(child);
        self->child = (int)child;
        CityFacA_QuestListInitNpcChild(self);
        break;
    case 6: skip = 1; break;
    }
    self->mode = mode;
    if (CityFacA_QuestListCountSelectable(self)) {
        last = self->field_1 - 1;
        if (self->field_3 < 0) self->field_3 = 0;
        for (;;) {
            if (last < self->field_3) { self->field_3 = 0; continue; }
            if (self->slots[self->field_3].active) break;
            self->field_3++;
        }
    }
    if (!skip) {
        if (self->mode == 0) label = 0;
        else if (self->mode == 1) label = 1;
        else if (self->mode == 2) label = 2;
        else if (self->mode == 3) label = 3;
        else if (self->mode == 5) label = 4;
        else label = 0;
        CityFacA_OverlayText_DrawLine(CityFacA_GuildLookupMessage(2, label), 18, 177, 2);
    }
}
