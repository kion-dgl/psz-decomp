// FUN_overlay_12__02131708 - readable. matched: src/ov012/FUN_overlay_12__02131708.c
/* Grant the selected title's reward item or meseta, mark it claimed, and refresh the list. */
#define OV_SELF_02131708
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_TitleReward_ClaimSelected(void)
{
    SelfObj *self = g_CityFacC_TitleRewardInst;
    if (!self) return;
    int cur_selected = self->slots[self->cur];
    int cur_count = 0;
    const char *table = CityFacC_CatalogData_GetRewardTable(&cur_count);
    if (cur_selected < 0 || cur_selected >= cur_count) return;
        signed char *profile = SaveMgr_GetActiveRecord(EquipBag_GetInstance());
        void *cur_inventory = EquipBag_GetInstance()->GetInv();
        const Choice *choice = CityFacC_RewardTable_GetForClass(table + 70 * cur_selected, profile[33], profile[32], profile[34]);
        if (choice) {
            char message[256];
            message[0] = 0;
            int success = 1;
            int ok = !choice->id.IsInvalid();
            if (ok) {
                Item16 item;
                item.id.b[0] = choice->id.b[0];
                item.id.b[1] = choice->id.b[1];
                item.id.b[2] = choice->id.b[2];
                item.id.b[3] = choice->id.b[3];
                G10_ItemSetStackCount(&item, choice->reward_qty);
                CityFacC_ShopStock_SetLootOverride(8, 1);
                ItemDesc_ApplyExtraMod(&item, 0);
                CityFacC_ShopStock_ClearLootOverride();
                success = (G8Inventory_AddItem(cur_inventory, &item, 0) != -1);
                const char *format;
                if (success)
                    format = CityFacC_CatalogText_Lookup(0, 14);
                else
                    format = CityFacC_CatalogText_Lookup(0, 13);
                if (format) {
                    char detail[32];
                    detail[0] = 0;
                    char name[27];
                    if (ItemName_FormatFull(name, &item, 1)) {
                        if (check_key(&item)) {
                            const char *quantity_format = CityFacC_CatalogText_Lookup(0, 23);
                            int quantity = G8Item_GetMesetaValue(&item);
                            char digits[8];
                            format_int(digits, quantity);
                            TextFmt_Printf(detail, 32, quantity_format, name, digits);
                        } else
                            PSZ_StrCopyPadControl1(detail, name, 32);
                    }
                    TextFmt_Printf(message, 256, format, detail);
                }
            } else {
                int expanded = ItemBag_AdjustCapacity(cur_inventory, choice->reward_qty);
                Player *player = EquipBag_GetInstance();
                if ((short)expanded >= 0 && (short)expanded <= player->max_cap)
                    player->cap = (short)expanded;
                const char *format = CityFacC_CatalogText_Lookup(0, 15);
                if (format) {
                    signed char capacity[3];
                    capacity[0] = g_CityFacC_TitleRewardKindMap[0];
                    capacity[1] = g_CityFacC_TitleRewardKindMap[1];
                    capacity[2] = g_CityFacC_TitleRewardKindMap[2];
                    capacity[0] += expanded / 10;
                    capacity[1] += expanded % 10;
                    TextFmt_Printf(message, 256, format, capacity);
                }
            }
            CityFacC_TitleReward_ShowDialog(self, message, 2, -1, CityFacC_TitleReward_OnDialogResult, 0);
            if (success) {
                StageAudio_PlayCue(6, 7, 0, 0, -1);
                CityFacC_TitleFlags_MarkBit(cur_selected, PlayRecord_GetActive() + 23);
                SaveStats_SyncInventoryRecs();
                self->done = 1;
            }
        }
}

#ifdef __cplusplus
}
#endif
