// FUN_overlay_19__0219b770 - readable. matched: src/ov019/FUN_overlay_19__0219b770.c
/* Enter Dark Falz's spawn intro state: trigger intro camera, disable hitboxes, spawn ground shadow aura, and lock party. */
#define OV_SELF_0219B770
#include "psz_ov019.h"

void BossDarkFalz_SpawnStateEnter(char *state)
{
    char *cam_slot = g_BossDarkFalz_CameraMgr;
    char *actor;
    BossDarkFalzVec3 spawn_pos;
    unsigned short yaw_angle;

    if (cam_slot) {
        cam_slot = OV_PTR_AT(char *, cam_slot, 0x58);
        if (cam_slot)
            DF_VCALL_INT(cam_slot, 22, 10);
    }
    actor = OV_PTR_AT(char *, state, 4);
    ColliderList_SetSlotActive(actor, 0, 0);
    ColliderList_SetSlotActive(actor, 1, 0);
    ColliderList_SetSlotActive(actor, 2, 0);
    ColliderList_SetSlotActive(actor, 3, 0);
    ColliderList_SetSlotActive(actor, 4, 0);
    ColliderList_SetSlotActive(actor, 5, 0);
    ColliderList_SetSlotActive(actor, 6, 0);
    spawn_pos = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
    yaw_angle = OV_U16_AT(actor, 0x44);
    spawn_pos.y = g_BossDarkFalz_SpawnHeights[2];
    OV_PTR_AT(BossDarkFalzVec3, actor, 0x38) = spawn_pos;
    if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
        void *aura = psz_new(56);
        if (aura)
            aura = BossDarkFalz_ShadowAuraCtor(aura, &spawn_pos, yaw_angle);
        BossDarkFalz_AddSubObj(actor, aura);
    }
    StageActor_LockFxBit(actor, 1);
    OV_S32_AT(state, 12) = 0;
    EnemyPoolMgr_LockPartyActors(g_BossDarkFalz_EnemyPoolMgr);
}
