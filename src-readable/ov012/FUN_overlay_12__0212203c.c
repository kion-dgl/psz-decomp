// FUN_overlay_12__0212203c - readable. matched: src/ov012/FUN_overlay_12__0212203c.c
/* Populate recruitable NPC allies, configure scroll bounds, and draw header. */
#define OV_SELF_0212203C
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#define OV012A_V_TASKSLOT_ISRECORDEMPTY_1
#include "psz_ov012_a.h"

void CityFacA_NpcMenuInit(int *self, int handle) {
    unsigned player[25];
    self[0] = handle;
    if (g_CityFacA_NpcPartyState[6] != -1) {
        CityFacA_NpcMenuInitVisibleCount(self, g_CityFacA_NpcPartyState[1]);
        CityFacA_NpcMenuDrawRoster(self);
    } else {
        g_CityFacA_NpcPartyState[1] = 0;
        g_CityFacA_NpcPartyState[2] = 0;
        g_CityFacA_NpcPartyState[0] = 0;
        CityFacA_NpcMenuBuildCandidates(self);
    }
    if (g_CityFacA_NpcPartyState[1] == 0) {
        CityFacA_OverlayText_DrawLine(CityFacA_GuildLookupMessage(1, 8), 48, 60, 2);
        self[4] = 1;
    } else {
        PSZ_Str16_Init(player);
        PSZ_Str16_Init(player + 4);
        if (SaveSlot_CopySummaryRecord(EquipBag_GetInstance(), player)) {
            char *p = OV_CPTR(player);
            if (TaskSlot_IsRecordEmpty(p))
                CityFacA_OverlayText_DrawLine(g_CityFacA_NpcMenuTitleStr, 160, 68, 2);
            else
                CityFacA_OverlayText_DrawLine(p + 2, 160, 68, 2);
        }
        CityFacA_OverlayText_DrawLine(CityFacA_GuildLookupMessage(1, 12), 22, 142, 2);
    }
}
