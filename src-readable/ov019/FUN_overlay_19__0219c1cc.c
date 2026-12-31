// FUN_overlay_19__0219c1cc - readable. matched: src/ov019/FUN_overlay_19__0219c1cc.c
/* Activate Dark Falz's orb barrier and spawn 4 orbiting prison orbs at 90-degree intervals. */
#define OV_SELF_0219C1CC
#include "psz_ov019.h"

void BossDarkFalz_OrbMeteorSpawnOrbs(int *state)
{
    int *actor = OV_PTR(int *, state[1]);
    BossDarkFalzVec3 boss_pos;
    unsigned short base_yaw;
    int orb_idx;

    BossDarkFalz_SetOrbsActive(actor, 1);
    boss_pos = OV_PTR_AT(BossDarkFalzVec3, actor, 56);
    base_yaw = OV_U16_AT(actor, 0x44);
    for (orb_idx = 0; orb_idx < DF_ORBIT_ORB_COUNT; orb_idx++) {
        BossDarkFalzVec3 rot_off, base_off;
        unsigned short orb_yaw;

        base_off.x = 0;
        base_off.y = 0;
        base_off.z = g_BossDarkFalz_OrbSpawnRadius;
        rot_off = base_off;
        orb_yaw = OV_U16(base_yaw + (orb_idx << 16) / DF_ORBIT_ORB_COUNT);
        Math_RotateVecY(&rot_off, orb_yaw);
        if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
            void *orb_obj = psz_new(116);
            if (orb_obj) {
                BossDarkFalzVec3 spawn_pos;
                G10_Vec3Add(&spawn_pos, &boss_pos, &rot_off);
                orb_obj = BossDarkFalz_OrbitOrbCtor(orb_obj, &spawn_pos, orb_yaw, orb_idx);
            }
            BossDarkFalz_AddSubObj(actor, orb_obj);
        }
    }
    BossDarkFalz_ResetOrbitPhaseAngle(actor);
}
