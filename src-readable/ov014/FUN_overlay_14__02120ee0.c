// FUN_overlay_14__02120ee0 - readable. matched: src/ov014/FUN_overlay_14__02120ee0.c
/* Handle confirm on a character slot (select existing or create new) or lower menu action button. */
#define OV_SELF_02120EE0
#include "psz_ov014.h"

int MainMenu_CharSelectOnConfirm(MainMenuCharSelect *panel, short *out_event)
{
    MainMenuCharRecord slot_rec;
    int selected = panel->selected_idx;

    if (selected >= 0 && selected < 3) {
        void *save_rec;
        int is_empty;
        SaveMgr_LoadCharacterSlot(EquipBag_GetInstance(), selected);
        save_rec = SaveMgr_GetActiveRecord(EquipBag_GetInstance());
        PSZ_Str16_Init(&slot_rec.primary_name);
        PSZ_Str16_Init(&slot_rec.secondary_name);
        MainMenu_CharRecPackFromSave(&slot_rec, save_rec);
        is_empty = !slot_rec.has_character;
        if (is_empty == 0) {
            void *preview;
            out_event[0] = 4;
            out_event[1] = 2;
            preview = MainMenu_PreviewGetInstance();
            if (preview)
                MainMenu_PreviewStageSlot(preview, selected, &slot_rec);
        } else {
            out_event[0] = 0xb;
            out_event[1] = 9;
        }
    } else if (selected == 3) {
        out_event[0] = 0xb;
        out_event[1] = 0xa;
    } else if (selected == 4) {
        out_event[0] = 0xb;
        out_event[1] = 2;
    }
    return 1;
}
