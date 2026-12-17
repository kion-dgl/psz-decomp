// FUN_overlay_12__0211f434 - readable. matched: src/ov012/FUN_overlay_12__0211f434.c
/* Populate available quest categories based on Wi-Fi, multiplayer, and story flags. */
#define OV_SELF_0211F434
#define OV012A_V_G_QUESTMODESTATE_2
#define OV012A_V_CITYFACA_QUESTROWSETCONTENT_2
#include "psz_ov012_a.h"

static inline int has_party(void) { return (QuestSave_GetModeState()[2] >= 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434; }

static inline int has_room(void) { return (OV012A_DEREF_S32(g_QuestModeState + 8) >= 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434; }

static inline int is_flag2(void) { return (g_StoryFlags & 2) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434; }

static inline int is_mode_zero(void) { return (QuestSession_ValidateStart() == 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434; }

void CityFacA_QuestListBuildCategories(int *self) {
    int count = 0;
    const CityFacA_Labels_0211F434 labels = g_CityFacA_CategoryMsgIds;
    CityFacA_Point_0211F434 position;
    int which;
    int i;
    for (which = 0; which < 4; which++) {
        int status;
        const char *text;
        int enabled;
        position.x = self[4] * (20 << 12) + (7 << 12);
        position.y = count * (17 << 12) + (29 << 12);
        switch (which) {
        case 0: {
            if (GameConfig_IsWifiEnabled(g_GameConfig) && GameConfig_GetLinkState(g_GameConfig) == 1) break;
            if (!G8NetMode_CanRecruitNpc(g_GameConfig) && (!G8NetMode_IsMultiplayer(g_GameConfig) || !CityFacA_GuildGetActiveSubMenu())) break;
            status = 0;
            text = CityFacA_GuildLookupMessage(0, labels.a[0]);
            enabled = 1;
            if (((QuestSave_GetModeState()[2] >= 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434)) {
                status = 2;
                enabled = 0;
            } else if (((OV012A_DEREF_S32(g_QuestModeState + 8) >= 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434) && OV012A_DEREF_S8(g_QuestModeState + 12) == 0) {
                if (((g_StoryFlags & 2) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434)) {
                    status = 2;
                    enabled = 0;
                } else
                    text = CityFacA_GuildLookupMessage(0, labels.a[4]);
            } else if (!((QuestSession_ValidateStart() == 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434)) {
                int mode = QuestSession_ValidateStart();
                if (mode != 3 && mode != 4) {
                    status = 2;
                    enabled = 0;
                }
            }
            CityFacA_QuestRowSetContent(OV_CPTR(self) + 712 + 288 * count, status, text, count, position, enabled);
            count++;
            break;
        }
        case 1: {
            if (GameConfig_IsWifiEnabled(g_GameConfig) && GameConfig_GetLinkState(g_GameConfig) == 1) break;
            if (G8NetMode_CanRecruitNpc(g_GameConfig) || (G8NetMode_IsMultiplayer(g_GameConfig) && CityFacA_GuildGetActiveSubMenu())) {
                int status = 0;
                const char *text = CityFacA_GuildLookupMessage(0, labels.a[1]);
                int enabled = 1;
                if (!((QuestSession_ValidateStart() == 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434)) {
                    if (((QuestSave_GetModeState()[2] >= 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434))
                        text = CityFacA_GuildLookupMessage(0, labels.a[6]);
                    else if (QuestSession_CanAbort() && !((g_StoryFlags & 2) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434))
                        text = CityFacA_GuildLookupMessage(0, labels.a[5]);
                    else {
                        int mode = QuestSession_ValidateStart();
                        if (mode != 3 && mode != 4) {
                            status = 2;
                            enabled = 0;
                        }
                    }
                }
                CityFacA_QuestRowSetContent(OV_CPTR(self) + 712 + 288 * count, status, text, count, position, enabled);
            } else if (((QuestSave_GetModeState()[2] >= 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434)) {
                const char *text = CityFacA_GuildLookupMessage(0, labels.a[6]);
                CityFacA_QuestRowSetContent(OV_CPTR(self) + 712 + 288 * count, 0, text, count, position, 1);
            } else {
                const char *text = CityFacA_GuildLookupMessage(0, labels.a[6]);
                CityFacA_QuestRowSetContent(OV_CPTR(self) + 712 + 288 * count, 2, text, count, position, 0);
            }
            count++;
            break;
        }
        case 2: {
            int mode;
            if (!G8NetMode_CanRecruitNpc(g_GameConfig)) break;
            enabled = 0;
            mode = OV012A_DEREF_S8(g_QuestModeState + 12);
            if (mode == 0 || mode == 2) {
                if (((OV012A_DEREF_S32(g_QuestModeState + 8) >= 0) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434) && !((g_StoryFlags & 2) ? CityFacA_E1_0211F434 : CityFacA_E0_0211F434))
                    enabled = 1;
                else
                    enabled = 0;
            }
            if (enabled)
                status = 0;
            else
                status = 2;
            text = CityFacA_GuildLookupMessage(0, labels.a[2]);
            CityFacA_QuestRowSetContent(OV_CPTR(self) + 712 + 288 * count, status, text, count, position, enabled);
            count++;
            break;
        }
        case 3:
            if (GameConfig_IsWifiEnabled(g_GameConfig)) {
                const char *text = CityFacA_GuildLookupMessage(0, labels.a[3]);
                CityFacA_QuestRowSetContent(OV_CPTR(self) + 712 + 288 * count, 0, text, count, position, 1);
                count++;
            }
            break;
        }
    }
    for (i = 0; i < count; i++)
        CityFacA_OverlayText_DrawLine(OV_CPTR(self) + 728 + 288 * i, 20 * self[4] + 11, 17 * i + 32, 2);
    self[1] = count;
}
