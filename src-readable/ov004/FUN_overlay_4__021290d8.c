// FUN_overlay_4__021290d8 - readable. matched: src/ov004/FUN_overlay_4__021290d8.c
/* Render the character name, level, playtime, and save timestamp on the save panel. */
#define OV_SELF_021290D8
#include "psz_ov004.h"

void FieldHud_SaveMenuDrawSummary(int *self) {
    char *session;
    void *base, *font;
    int table, handle, xy[2], minutes;
    unsigned int seconds, rem;
    const signed char *text;
    if (self[0]) {
        if (self[6] == 0) {
            if (G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) {
                session = SaveMgr_GetActiveRecord(EquipBag_GetInstance());
                TextBoxCanvas_ClearSurface(OV_VPTR(self[0]), 0);
                TextLayer_DrawControlStr(OV_VPTR(self[0]), OV_PTR(signed char *, session) + 2, 0, 0, 2);
                base = Gp2_MsgMgrGetInstance();
                if (!base) return;
                table = QuestTracker_GetSubState(G8InteractPrompt_Get());
                text = ResourceTable_LookupEntry(base, table, 1, FieldHud_GetPaletteId(session));
                TextLayer_DrawControlStr(OV_VPTR(self[0]), text, 70, 0, 2);
                table = QuestTracker_GetActiveId(G8InteractPrompt_Get());
                text = ResourceTable_LookupEntry(base, table, 0, 20);
                if (text) TextLayer_DrawControlStr(OV_VPTR(self[0]), text, 160, 0, 2);
                text = ResourceTable_LookupEntry(base, table, 0, 21);
                if (text) TextLayer_DrawControlStr(OV_VPTR(self[0]), text, 0, 12, 2);
                text = ResourceTable_LookupEntry(base, table, 0, 22);
                if (text) TextLayer_DrawControlStr(OV_VPTR(self[0]), text, 0, 24, 2);
                self[6] = 1;
            }
        } else {
            font = G8TextHud_GetInstance();
            if (!font) return;
            handle = G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank());
            xy[0] = 0xce000;
            xy[1] = 0xec000;
            HudNumber_DrawCounter(font, xy, 2, 3, self[7], -1, -1, 8, 0);
            FieldHud_SaveMenuDrawTimestamp(self);
            xy[0] = 0x69000;
            xy[1] = 0x104000;
            seconds = (unsigned int)self[8];
            minutes = seconds / 60;
            rem = seconds % 60;
            if (minutes > 999) minutes = 999;
            HudNumber_DrawCounter(font, xy, 2, 3, minutes, -1, -1, 8, 0);
            xy[0] += 0x17000;
            G9UiIcon_DrawAt(49, xy[0], xy[1], handle);
            xy[0] += 0x7000;
            QuestHud_SpawnToast(font, xy[0], xy[1], 2, 2, rem, 1);
        }
    }
}
