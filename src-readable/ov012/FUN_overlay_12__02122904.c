// FUN_overlay_12__02122904 - readable. matched: src/ov012/FUN_overlay_12__02122904.c
/* Reset field chat masks and enable trigger bits for recruited NPC allies. */
#define OV_SELF_02122904
#include "psz_ov012_a.h"

void CityFacA_NpcPartyApplyChatMasks(void) {
    FieldChatMgr_ResetMasks(G10_AiMgrGetInstance());
    if (g_CityFacA_NpcPartyState[2] > 0) {
        int i;
        for (i = 0; i < g_CityFacA_NpcPartyState[2]; i++)
            FieldChatMgr_SetTriggerBit(G10_AiMgrGetInstance(), g_CityFacA_NpcSelectedIds[i]);
    }
}
