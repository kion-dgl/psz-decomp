// FUN_overlay_19__0219a2f0 - readable. matched: src/ov019/FUN_overlay_19__0219a2f0.c
/* Scan nearby party members to arm an orbiting orb's capture collider, sync its boss part hitbox, and update its minimap dot. */
#define OV_SELF_0219A2F0
#define OV019_CUSTOM_TUNING
#include "psz_ov019.h"

void BossDarkFalz_OrbitOrbUpdateHitAndMap(char *orb, void *actor)
{
    int orb_state = OV_S32_AT(orb, 0x24);
    int can_scan = 1;

    if (OV_U32(orb_state - 3) <= 3 && ((1 << (orb_state - 3)) & 0xd))
        can_scan = 0;
    if (can_scan == 1) {
        int nearest_dist = g_BossDarkFalz_TuningTable.orb_scan_max_dist;
        if (OV_S32_AT(orb, 0x10) < 0x2000) {
            BossDarkFalzVec3 orb_pos = OV_PTR_AT(BossDarkFalzVec3, orb, 0xc);
            int slot_idx = 0;
            orb_pos.y = 0;
            do {
                char *player = OV_CPTR(BossDarkFalz_ResolveWarpablePlayer(orb, slot_idx));
                if (player) {
                    BossDarkFalzVec3 delta_pos, player_pos;
                    OvVs32 dist_fx;
                    vec3_copy(&player_pos, OV_OFF_PTR(player, 0x9c));
                    G10_Vec3Sub(&delta_pos, &player_pos, &orb_pos);
                    G10_Vec3Length(OV_PTR(int *, &dist_fx), &delta_pos);
                    can_scan = !(dist_fx >= nearest_dist);
                    if (DF_NEZ(can_scan))
                        nearest_dist = dist_fx;
                }
                slot_idx++;
            } while (slot_idx <= 3);
        }
        can_scan = !(nearest_dist > g_BossDarkFalz_TuningTable.orb_hit_thresh);
        if (DF_NEZ(can_scan))
            OV_S32_AT(orb, 0x64) = 10;
    }
    if (OV_S32_AT(orb, 0x64) > 0) {
        if (OV_S32_AT(orb, 0x38) == g_BossDarkFalz_InvalidCollider)
            OV_S32_AT(orb, 0x38) = EffectPool_AllocSlot(actor, 4, 0, 0);
        ColliderPool_SetSlotPos(actor, OV_S32_AT(orb, 0x38), OV_OFF_PTR(orb, 0xc));
        OV_S32_AT(orb, 0x64) -= 1;
    } else {
        int invalid_id = g_BossDarkFalz_InvalidCollider;
        if (OV_S32_AT(orb, 0x38) != invalid_id) {
            ColliderPool_ReleaseSlot(actor, OV_S32_AT(orb, 0x38));
            OV_S32_AT(orb, 0x38) = invalid_id;
        }
    }
    can_scan = !(OV_S32_AT(orb, 0x24) == 3);
    if (can_scan == 1)
        ColliderList_SetSlotParams(actor, OV_S32_AT(orb, 0x3c), OV_S32_AT(orb, 0xc), OV_S32_AT(orb, 0x14));
    else
        G9EnemyPart_SetHitFlag(actor, OV_S32_AT(orb, 0x3c), 0);
    {
        int pos_x = OV_S32_AT(orb, 0xc);
        int pos_z = OV_S32_AT(orb, 0x14);
        int dot_mode = 0;
        int orb_slot = OV_S32_AT(orb, 0x28);
        if (OV_S32_AT(orb, 0x60) <= 0)
            dot_mode = 2;
        FieldHud_MinimapUpdateEntityDot(FieldHud_MinimapGetInstanceRaw(), pos_x, pos_z, orb_slot + 1, dot_mode);
    }
}
