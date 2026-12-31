// FUN_overlay_12__0211fdac - readable. matched: src/ov012/FUN_overlay_12__0211fdac.c
/* Handle input, completion icons, and rows for the mission selection page. */
#define OV_SELF_0211FDAC
#define OV012A_V_QUESTMANAGER_GETQUESTTEXT_2
#define OV012A_V_VEC16_ZERO_1
#define OV012A_V_G10_ICONAPPLYDEFAULTS_1
#define OV012A_V_SUBHUDSPRITE_SUBMIT_1
#define OV012A_V_CITYFACA_OVERLAYTEXT_DRAWLINE_1
#define OV012A_V_CITYFACA_QUESTEXT_ISCOMPLETED_1
#define OV012A_V_CITYFACA_SHAREDRES_GETHANDLE_2
#include "psz_ov012_a.h"

void CityFacA_QuestListUpdateMission(CityFacA_Self_0211FDAC *self) {
    int base, total, limit, idx, i; CityFacA_Entry_0211FDAC *e; CityFacA_Draw_0211FDAC draw; char *state; unsigned int key;
    CityFacA_QuestListHandleScroll(self);
    base = self->field_10;
    total = self->total;
    limit = self->limit;
    if (OV012A_IS_NZ(self->dirty)) {
        self->dirty = 0;
        CityFacA_QuestListSetClipRect(self);
        idx = self->start_idx;
        for (i = 0; idx < total && i < limit; i++, idx++) {
            e = &self->entries[idx];
            void *text = QuestManager_GetQuestText(CombatAudio_GetMgr(), e->field_0, e->field_4, 0, e->field_8);
            CityFacA_OverlayText_DrawLine(text, base * 20 + 21, (base + i) * 17 + 32, 2);
        }
    }
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    draw.x = base * 0x14000 + 4096;
    state = PlayRecord_GetActive();
    key = self->keys[self->field_18 - 1];
    idx = self->start_idx;
    for (i = 0; idx < total && i < limit; i++, idx++) {
        e = &self->entries[idx];
        if (e->field_4 == 1)
            draw.glyph = 8;
        else if (e->field_4 == 2) {
            if (OV012A_IS_NZ(CityFacA_QuestExt_IsCompleted(state + 404, e->field_0, key)))
                continue;
            draw.glyph = 3;
        } else
            continue;
        draw.y = (i + base) * 0x11000 + 131072;
        SubHudSprite_Submit(&draw, CityFacA_SharedRes_GetHandle(7));
    }
    CityFacA_QuestListDrawRowCursor(self);
    CityFacA_QuestListDrawScrollArrows(self);
}
