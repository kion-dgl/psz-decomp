// FUN_overlay_19__0219b8e0 - readable. matched: src/ov019/FUN_overlay_19__0219b8e0.c
/* Exit Dark Falz's spawn intro state: snap to combat height, enable body hitboxes, unlock party, and notify chat manager. */
#define OV_SELF_0219B8E0
#include "psz_ov019.h"

void BossDarkFalz_SpawnStateExit(int *state)
{
    int *actor = OV_PTR(int *, state[1]);
    BossDarkFalzVec3 pos = OV_PTR_AT(BossDarkFalzVec3, actor, 56);

    pos.y = g_BossDarkFalz_SpawnHeights[1];
    OV_PTR_AT(BossDarkFalzVec3, actor, 56) = pos;
    ColliderList_SetSlotActive(actor, 0, 1);
    ColliderList_SetSlotActive(actor, 2, 1);
    EnemyPoolMgr_UnlockPartyActors(OV_VPTR_AT(g_BossDarkFalz_EnemyPoolMgrRaw, 0));
    FieldChatMgr_ForwardDefault(G10_AiMgrGetInstance(), actor[3]);
}
