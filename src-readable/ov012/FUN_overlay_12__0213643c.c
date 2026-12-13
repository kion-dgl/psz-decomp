// FUN_overlay_12__0213643c - readable. matched: src/ov012/FUN_overlay_12__0213643c.c
/* Format the mission/password reward summary popup and populate pending reward slots. */
#define OV_SELF_0213643C
#include "psz_ov012_c.h"

void CityFacC_PassReward_PrepareDelivery(Exchange *self)
{
    /* note: stack layout order required for byte-identical frame offsets */
    char cur_text[256];
    char cur_name[21];
    char cur_total[9];
    Key header;
    char cur_quantity[3];
    int idx;
    const char *format;
    if (((QuestSave_GetModeState()[2] >= 0) ? E1 : E0) == 0) {
        CityFacC_PassReward_ClearPopupFlag();
        format = CityFacC_MsgPopup_ShowByKey(1, 17);
        CityFacC_MsgPopup_FormatPrintf(format, 0, 2, -1, 0, 1, 0, 0, 0);
    } else {
        CityFacC_PassReward_LoadMissionRewards(self);
        cur_text[0] = 0;
        if (self->count > 0) {
            for (idx = 0; idx < self->count; idx++) {
                header = *(const Key *)&self->rows[idx];
                if (ItemText_ReadDesc(cur_name, &header, 1)) {
                    TextFmt_Printf(cur_text, 256, g_CityFacC_PassRewardFmtStrings[1], cur_text, cur_name);
                    if (ItemSlot_HasQuantity(&header)) {
                        CityFacC_PassReward_FormatDecimal(cur_quantity, 3, G8Item_GetMesetaValue(&self->rows[idx]));
                        format = CityFacC_MsgPopup_ShowByKey(1, 10);
                        TextFmt_Printf(cur_text, 256, format, cur_text, cur_quantity);
                    }
                }
                TextFmt_Printf(cur_text, 256, g_CityFacC_PassRewardFmtStrings[1], cur_text, g_CityFacC_PassRewardFmtStrings[0]);
            }
        }
        if (self->total > 0) {
            CityFacC_PassReward_FormatDecimal(cur_total, 9, self->total);
            format = CityFacC_MsgPopup_ShowByKey(1, 11);
            TextFmt_Printf(cur_text, 256, format, cur_text, cur_total);
        }
        format = CityFacC_MsgPopup_ShowByKey(1, 9);
        CityFacC_MsgPopup_FormatPrintf(format, cur_text, 2, -1, 0, 0, (unsigned)CityFacC_PassReward_GrantAll, 0, 1);
    }
    self->state = 1;
}
