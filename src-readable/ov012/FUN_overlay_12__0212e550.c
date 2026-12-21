// FUN_overlay_12__0212e550 - readable. matched: src/ov012/FUN_overlay_12__0212e550.c
/* Construct the Quest Record sub-view and index cleared quests by category. */
#define OV_SELF_0212E550
#include "psz_ov012_b.h"

void *CityFacB_QuestCatalog_Ctor(ObjE550 *self, void *owner) {
    char *progress;
    int cat, i, j, total;

    CityFac_Task_Ctor(self, owner, 0);
    self->vtbl = g_CityFacB_QuestCatalogVtbl;
    self->fld_40 = 0;
    self->fld_44 = -1;
    FbMem_ZeroBytes(self->active, 20);
    self->active_count = 0;
    self->fld_60 = 0;
    FbMem_ZeroBytes(self->counts, 20);
    CityFac_ScrollState_Reset(self->sub1);
    self->fld_218 = 0;
    self->f21c = 1;
    CityFacB_QuestPreview_Ctor(self->sub2);
    progress = PlayRecord_GetActive() + 404;
    for (cat = 0; cat < 3; cat++) {
        int reached;
        self->counts[cat] = 0;
        reached = *OV_U16PTR((progress + 188 + cat * 2));
        for (i = 0; i < 7; i++) {
            if (reached < g_CityFacB_QuestCategoryMap[cat][i])
                break;
            self->rows[cat][i][0] = 0;
            self->rows[cat][i][1] = g_CityFacB_QuestCategoryMap[cat][i];
            self->counts[cat]++;
        }
    }
    self->counts[3] = 0;
    self->counts[4] = 0;
    for (i = 0; i < 29; i++) {
        total = 0;
        for (j = 0; j < 3; j++)
            total += CityFacB_QuestRecord_GetClearCount(progress, i, j);
        if (total > 0) {
            if (i < 15) {
                self->listA[self->counts[3]][0] = OV_S16(total);
                self->listA[self->counts[3]][1] = g_Arm9_QuestIdTable[i];
                self->counts[3]++;
            } else {
                self->listB[self->counts[4]][0] = OV_S16(total);
                self->listB[self->counts[4]][1] = g_Arm9_QuestIdTable[i] + 120000;
                self->counts[4]++;
            }
        }
    }
    for (i = 0; i < 5; i++)
        if (self->counts[i] > 0)
            { self->active[self->active_count] = i; self->active_count++; }
    CityFacB_QuestCatalog_ShowCategories(self);
    CityFac_Task_RequestClose(self, 1);
    return self;
}
