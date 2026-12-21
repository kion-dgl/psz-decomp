// FUN_overlay_12__0212236c - readable. matched: src/ov012/FUN_overlay_12__0212236c.c
/* Render the player and recruited NPC ally names and stats in the roster pane. */
#define OV_SELF_0212236C
#define OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_1
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#include "psz_ov012_a.h"

void CityFacA_NpcMenuDrawRoster(void *self) {
    unsigned player[25];
    int i;
    CityFacA_OverlayText_SetClipRect(0, 0, 256, 132);
    if (g_CityFacA_NpcPartyState[1]) {
        PSZ_Str16_Init(player);
        PSZ_Str16_Init(player + 4);
        if (SaveSlot_CopySummaryRecord(EquipBag_GetInstance(), player) == 1) {
            char *p = OV_CPTR(player);
            if (TaskSlot_IsRecordEmpty(p))
                CityFacA_OverlayText_DrawLine(g_CityFacA_NpcRosterFmtStr, 160, 68, 2);
            else
                CityFacA_OverlayText_DrawLine(p + 2, 160, 68, 2);
        }
    }
    for (i = 0; i < g_CityFacA_NpcPartyState[1]; i++)
        CityFacA_OverlayText_DrawLine(CityFacA_NpcExt_GetPortraitHandle(0, g_CityFacA_NpcCandidateTable[i].id), 24, (unsigned)i * 18 + 68, 2);
    for (i = 1; i < g_CityFacA_NpcPartyState[2] + 1; i++)
        CityFacA_OverlayText_DrawLine(CityFacA_NpcExt_GetPortraitHandle(0, g_CityFacA_NpcSelectedIds[i - 1]), 160, (unsigned)i * 18 + 68, 2);
    if (g_CityFacA_NpcPartyState[1])
        CityFacA_NpcMenuUpdate(self);
}
