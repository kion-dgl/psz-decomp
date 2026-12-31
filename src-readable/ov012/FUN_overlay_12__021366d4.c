// FUN_overlay_12__021366d4 - readable. matched: src/ov012/FUN_overlay_12__021366d4.c
/* Deliver all pending reward items into player inventory or open storage fallback if full. */
#define OV_SELF_021366D4
#include "psz_ov012_c.h"

void CityFacC_PassReward_GrantAll(void)
{
    char cur_name[24];
    Key header, temp;
    u8 *cur_self = g_CityFacC_PassRewardInst;
    int count, i, entry;
    const void *argument;
    const char *format;
    if (!cur_self) return;
    ItemIdKey_Clear(&header);
    for (i = 0; i < *OV012C_S32PTR((cur_self + 84)); i++) {
        u8 *row = cur_self + 20 * i;
        if (*OV012C_S32PTR((row + 20))) {
            temp = *(const Key *)(row + 4);
            header.b[0] = temp.b[0];
            header.b[1] = temp.b[1];
            header.b[2] = temp.b[2];
            header.b[3] = temp.b[3];
            break;
        }
    }
    if (((((((unsigned)header.b[0] << 24) | ((unsigned)header.b[1] << 16) | ((unsigned)header.b[2] << 8) | header.b[3]) == ~0U) ? E1 : E0) == 0)) {
        entry = 6;
        argument = 0;
        if (ItemSlot_HasQuantity(&header) && ItemText_ReadDesc(cur_name, &header, 1)) {
            entry = 7;
            argument = cur_name;
        }
        format = CityFacC_MsgPopup_ShowByKey(1, entry);
        CityFacC_MsgPopup_FormatPrintf(format, argument, 2, -1, 0, 1, 0, 0, 0);
        StageAudio_PlayCue(0, 5, 0, 0, -1);
    } else {
        format = CityFacC_MsgPopup_ShowByKey(1, 13);
        CityFacC_MsgPopup_FormatPrintf(format, 0, 2, -1, 0, 1, 0, 0, 0);
        G8FieldMenu_OpenMode(g_FieldSignalMgr, 13);
        CityFacC_MissionEntry_ResetAll();
        CityFacC_PassReward_ClearPopupFlag();
        StageAudio_PlayCue(6, 7, 0, 0, -1);
    }
}
