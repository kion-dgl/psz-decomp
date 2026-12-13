// FUN_overlay_19__02197f98 - readable. matched: src/ov019/FUN_overlay_19__02197f98.c
/* Construct a Dark Falz boss actor, clear its 40 sub-object slots, and configure arena camera mode 9. */
#define OV_SELF_02197F98
#include "psz_ov019.h"

char *BossDarkFalz_Ctor(char *actor, int spawn_id)
{
    int slot_idx;
    char *cam_slot;

    EnemyActor_Ctor(actor, spawn_id, 0x44);
    OV_VPTR_AT(actor, 0) = g_BossDarkFalz_ActorVtable;
    OV_S32_AT(actor, 0xd4) = 0;
    FbMem_ZeroBytes(OV_OFF_PTR(actor, 0xd8), 160);
    OV_S32_AT(actor, 0x178) = 0;
    OV_S32_AT(actor, 0x17c) = 0;
    OV_S32_AT(actor, 0x180) = 0;
    OV_S32_AT(actor, 0x184) = 0;
    OV_S32_AT(actor, 0x188) = 0;
    OV_U16_AT(actor, 0x18c) = 0;
    OV_S32_AT(actor, 0x190) = 0;
    OV_S32_AT(actor, 0x194) = 0;
    OV_S32_AT(actor, 0x198) = 0;
    OV_S32_AT(actor, 0x19c) = 0;
    OV_S32_AT(actor, 0xb4) = 30;
    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++)
        OV_OFF_T(int, actor, 0xd8)[slot_idx] = 0;
    cam_slot = g_BossDarkFalz_CameraMgr;
    if (cam_slot) {
        cam_slot = OV_PTR_AT(char *, cam_slot, 0x5c);
        if (cam_slot)
            DF_VCALL_INT(cam_slot, 21, 9);
    }
    OV_S32_AT(actor, 0x188) = DF_FX_ONE;
    OV_U16_AT(actor, 0x18c) = DF_YAW_HALF_TURN;
    return actor;
}
