// FUN_overlay_11__02123084 - readable. matched: src/ov011/FUN_overlay_11__02123084.c
/* Commit the draft character to the active save slot, initializing stats, starter gear, and palette for new characters. */
#define OV_SELF_02123084
#include "psz_ov011.h"

void CharCreate_DraftCommitToSave(CharCreateDraft *draft)
{
    unsigned int starter_mag[4];
    CharCreateDraft *save_rec;
    int item_idx, page_idx, btn_idx;
    int bag_slot;

    if (!G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance()))
        return;
    save_rec = OV_PTR(CharCreateDraft *, SaveMgr_GetActiveRecord(EquipBag_GetInstance()));
    CharCreate_DraftSyncGenderAndClass(draft);
    save_rec->appearance[0] = draft->appearance[0];
    save_rec->appearance[1] = draft->appearance[1];
    save_rec->appearance[2] = draft->appearance[2];
    save_rec->appearance[3] = draft->appearance[3];
    save_rec->appearance[4] = draft->appearance[4];
    save_rec->appearance[5] = draft->appearance[5];
    save_rec->appearance[6] = draft->appearance[6];
    save_rec->appearance[7] = draft->appearance[7];
    save_rec->name_primary = draft->name_primary;
    save_rec->name_backup = draft->name_backup;
    save_rec->race_class[0] = draft->race_class[0];
    save_rec->race_class[1] = draft->race_class[1];
    save_rec->race_class[2] = draft->race_class[2];
    save_rec->race_class[3] = draft->race_class[3];
    if (g_CharCreate_ModeFlags[1] == 1) {
        save_rec->initialized_flag = 1;
        SaveMgr_StartSlotRead(EquipBag_GetInstance());
        return;
    }
    if (g_CharCreate_LevelDataMgr) {
        StageDataMgr_LoadFromZarc(save_rec);
        LevelDataMgr_InitLevel1Stats(save_rec, save_rec->mag_and_pad);
        LevelDataMgr_ReleaseTable();
    }
    CharCreate_DraftBuildStarterMag(draft, starter_mag);
    bag_slot = G8Inventory_AddItem(EquipBag_GetInstance() + 16, starter_mag, 0);
    if (bag_slot != -1)
        EquipBag_EquipMag(EquipBag_GetInstance(), bag_slot);
    if (draft->appearance[0] < CHARCREATE_CLASS_COUNT) {
        bag_slot = G8Inventory_AddItem(EquipBag_GetInstance() + 16, g_CharCreate_StarterWeapons[draft->appearance[0]], 0);
        if (bag_slot != -1)
            SlotTable_ActivateEntry(EquipBag_GetInstance(), bag_slot);
        bag_slot = G8Inventory_AddItem(EquipBag_GetInstance() + 16, g_CharCreate_StarterArmorItem, 0);
        if (bag_slot != -1)
            G8ActionMgr_RecordPrimary(EquipBag_GetInstance(), bag_slot);
    }
    for (item_idx = 0; item_idx < 2; item_idx++)
        G8Inventory_AddItem(EquipBag_GetInstance() + 16, g_CharCreate_StarterConsumables[item_idx], 0);
    save_rec->meseta = CHARCREATE_STARTER_MESETA;
    if (draft->race_class[2] == 2)
        save_rec->cast_trap_flag = 1;
    if (draft->race_class[2] >= 0 && draft->race_class[2] < 3) {
        for (page_idx = 0; page_idx < 2; page_idx++) {
            for (btn_idx = 0; btn_idx < 3; btn_idx++) {
                save_rec->action_palette[page_idx][btn_idx].action_id =
                    g_CharCreate_StarterPalettes[draft->race_class[2]][page_idx][btn_idx];
                save_rec->action_palette[page_idx][btn_idx].active = 1;
            }
        }
    }
    save_rec->initialized_flag = 1;
    SaveMgr_StartSlotRead(EquipBag_GetInstance());
}
