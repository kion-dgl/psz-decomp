// FUN_overlay_12__0211fbb4 - readable. matched: src/ov012/FUN_overlay_12__0211fbb4.c
/* Process navigation and render entries for the main category/difficulty list. */
#define OV_SELF_0211FBB4
#define OV012A_V_G_QUESTMODESTATE_1
#define OV012A_V_G_GAMECONFIG_2
#define OV012A_V_G8FIELDMENU_OPENMODE_1
#define OV012A_V_QUESTSAVE_GETMODESTATE_1
#include "psz_ov012_a.h"

void CityFacA_QuestListUpdateMain(char *self) {
    char *first, *second;
    unsigned stage;
    int allowed;
    CityFacA_QuestListHandleRowInput(self);
    CityFacA_QuestListHandlePageInput(self);
    if (GameConfig_IsWifiEnabled(&g_GameConfig) && GameConfig_GetLinkState(&g_GameConfig) == 1) return;
    if (!G8NetMode_CanRecruitNpc(&g_GameConfig)) {
        if (!G8NetMode_IsMultiplayer(&g_GameConfig)) return;
        if (!CityFacA_GuildGetActiveSubMenu()) return;
    }
    stage = OV012A_DEREF_U32(self + 3048);
    if (stage == 0) {
        if (((g_QuestModeState.field_8 >= 0) ? CityFacA_E1_0211FBB4 : CityFacA_E0_0211FBB4) == 0) return;
        if (((g_StoryFlags & 2) ? CityFacA_E1_0211FBB4 : CityFacA_E0_0211FBB4) == 0) return;
        if (OV012A_IS_NZ(g_QuestModeState.fc)) return;
        if (!G8FieldMenu_OpenMode(g_FieldMenuCtrl, 7)) return;
        OV012A_DEREF_U32(self + 3048) = 1;
        return;
    }
    if (stage != 1) return;
    first = self + 712;
    second = self + 1000;
    if (OV012A_DEREF_U32(self + 16)) return;
    if (!OV012A_DEREF_U32(first + 284) || OV012A_DEREF_U16(first) != 2 || OV012A_DEREF_U32(first + 280) || OV012A_DEREF_U32(first + 276)) return;
    if (!OV012A_DEREF_U32(second + 284) || OV012A_DEREF_U16(second) != 2 || OV012A_DEREF_U32(second + 280) || OV012A_DEREF_U32(second + 276) != 1) return;
    allowed = 1;
    if (OV012A_IS_NZ(((OV012A_DEREF_S32(QuestSave_GetModeState() + 8) >= 0) ? CityFacA_E1_0211FBB4 : CityFacA_E0_0211FBB4))) allowed = 0;
    else if (((QuestSession_ValidateStart() == 0) ? CityFacA_E1_0211FBB4 : CityFacA_E0_0211FBB4) == 0) {
        int status = QuestSession_ValidateStart();
        if (status != 3 && status != 4) allowed = 0;
    }
    if (allowed) {
        OV012A_DEREF_U16(first) = 0;
        OV012A_DEREF_U32(first + 280) = 1;
        OV012A_DEREF_U16(second) = 0;
        OV012A_DEREF_U32(second + 280) = 1;
        OV012A_DEREF_U32(self + 3048) = 2;
        OV012A_DEREF_U32(self + 12) = OV012A_DEREF_U32(first + 276);
    }
}
