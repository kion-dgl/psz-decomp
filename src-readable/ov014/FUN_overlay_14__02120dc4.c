// FUN_overlay_14__02120dc4 - readable. matched: src/ov014/FUN_overlay_14__02120dc4.c
/* Construct the character selection panel, load all 3 save slots into cards, and restore focus. */
#define OV_SELF_02120DC4
#include "psz_ov014.h"

void *MainMenu_CharSelectCtor(MainMenuCharSelect *panel)
{
    MainMenuCharRecord slot_records[3];
    MainMenuPreview *preview;
    int slot_idx;

    ShopRangeCursor_Ctor(panel, 5, 1);
    panel->vtable = OV_U32(g_MainMenu_CharSelectVtable);
    crt_construct_array(panel->cards, 3, 72, OV_VPTR(MainMenu_SlotCardCtor), OV_VPTR(MainMenu_SlotCardDtor));
    panel->prev_selected = -1;
    preview = MainMenu_PreviewGetInstance();
    if (preview) {
        int active_slot = preview->current_slot;
        if (active_slot >= 0 && active_slot < 5) {
            panel->option_count = 5;
            panel->selected_idx = active_slot;
        }
    }
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    PSZ_Str16_Init(&slot_records[0].primary_name);
    PSZ_Str16_Init(&slot_records[0].secondary_name);
    MainMenu_CharRecInitNames(&slot_records[1]);
    MainMenu_CharRecInitNames(&slot_records[2]);

    for (slot_idx = 0; slot_idx < 3; slot_idx++) {
        MainMenu_CharRecClear(&slot_records[slot_idx]);
        if (SaveMgr_LoadCharacterSlot(EquipBag_GetInstance(), slot_idx))
            MainMenu_CharRecPackFromSave(&slot_records[slot_idx], SaveMgr_GetActiveRecord(EquipBag_GetInstance()));
        slot_records[slot_idx].slot_idx = OV_U8(slot_idx);
        slot_records[slot_idx].card_x = 0x80;
        slot_records[slot_idx].card_y = OV_U8(slot_idx * 27 + 44);
        MainMenu_SlotCardSetRecord(&panel->cards[slot_idx], &slot_records[slot_idx]);
    }
    SubHudMgr_GetOrCreate()->hud_mode = 4;
    return panel;
}
