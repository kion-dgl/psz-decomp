// FUN_overlay_31__021988b4 - readable. matched: src/ov031/FUN_overlay_31__021988b4.c
/* Destroy the orbiting orb part, spawn burst particles, and hide its model part. */
#define OV_SELF_021988B4
#include "psz_ov031.h"

void BossMother_OrbPartDestroy(BossMotherOrbPart *orb)
{
    if (orb->state != 5) {
        orb->state = 5;
        if (orb->owner_actor) {
            BossMotherFxReq req;
            int idx;

            req.ids[0] = 65535;
            req.ids[1] = 65535;
            for (idx = 0; idx < 5; idx++)
                req.ids[idx + 2] = 65535;
            req.slot_a = BOSS_MOTHER_HANDLE_NONE;
            req.slot_b = BOSS_MOTHER_HANDLE_NONE;
            req.life = BOSS_MOTHER_FX_ONE;
            req.flags = 0;
            vec3_set(&req.pos, 0, 0, 0);
            vec3_set(&req.scale, BOSS_MOTHER_FX_ONE, BOSS_MOTHER_FX_ONE, BOSS_MOTHER_FX_ONE);
            req.rot[0] = 0;
            req.rot[1] = 0;
            req.rot[2] = 0;
            req.rot[3] = 0;
            req.param_40 = BOSS_MOTHER_HANDLE_NONE;
            req.param_44 = BOSS_MOTHER_HANDLE_NONE;
            req.param_48 = BOSS_MOTHER_HANDLE_NONE;
            req.param_4c = BOSS_MOTHER_HANDLE_NONE;
            req.param_50 = 0;
            req.flags |= 2;
            req.kind = 149;
            req.owner_id = BOSS_MOTHER_HANDLE_NONE;
            req.damage_scale = 0;
            req.tier = 0;
            req.kind = 40;
            req.owner_id = OV_PTR(int *, orb->owner_actor)[3];
            req.pos = orb->current_pos;
            G10_ProjSpawnObject(&req, 0, 0);
            ModelPartList_SetPartVisible(orb->owner_actor, orb->part_index, 0);
        }
    }
}
