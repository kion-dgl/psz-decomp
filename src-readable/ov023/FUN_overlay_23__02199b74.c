// FUN_overlay_23__02199b74 - readable. matched: src/ov023/FUN_overlay_23__02199b74.c
/* Spawn Mother melee, shot, or technique attack projectiles by type. */
#define OV_SELF_02199B74
#include "psz_ov023.h"

void EnemyTower_MotherSpawnAttack(void *actor_obj, unsigned int attack_type)
{
    int attack_fx_id, proj_kind, attack_variant, target_dist, base_val, target_slot;
    void *spawned_obj, *target_actor;
    EnemyTowerProjRequest req_main, req_target;
    EnemyTowerVec3 spawn_pos, tgt_pos_a, tgt_pos_b, diff_vec;

    if (!(g_EnemyTower_MotherProjInitGuard & 1)) {
        g_EnemyTower_MotherProjHeight = 0x1800;
        g_EnemyTower_MotherProjInitGuard |= 1;
    }
    proj_kind = g_EnemyTower_MotherAttackKinds[attack_type];
    attack_variant = 0;
    spawned_obj = EffectPool_FindBone(actor_obj, g_EnemyTower_MotherAttackBoneIds[attack_type]);
    if (spawned_obj)
        attack_variant = OV_S8_AT(spawned_obj, 13);
    attack_fx_id = g_EnemyTower_MotherAttackFxIds[attack_type];
    switch (attack_type) {
    case 0:
    case 1:
    case 2:
    case 3: {
        unsigned short spawn_yaw;
        G10_ProjDescInit(&req_main);
        OV_S32_AT(&req_main, 84) = attack_fx_id;
        OV_S32_AT(&req_main, 88) = OV_S32_AT(actor_obj, 12);
        spawn_pos = OV023_VEC3_AT(actor_obj, 56);
        spawn_pos.y = g_EnemyTower_MotherProjHeight;
        spawn_yaw = OV_U16_AT(actor_obj, 68);
        OV023_VEC3_AT(&req_main, 32) = spawn_pos;
        OV_U16_AT(&req_main, 58) = spawn_yaw;
        OV_S32_AT(&req_main, 96) = proj_kind;
        if (attack_type == 1) {
            target_dist = 0x2000;
            if (g_EnemyTower_LocalPlayerPtr) {
                EnemyTowerVec3 *cur_pos = &OV023_VEC3_AT(actor_obj, 56);
                vec3_copy(&tgt_pos_a, OV023_PTR_ADD(g_EnemyTower_LocalPlayerPtr, 156));
                tgt_pos_a.y = 0;
                vec3_set(&diff_vec, cur_pos->x - tgt_pos_a.x, cur_pos->y - tgt_pos_a.y, cur_pos->z - tgt_pos_a.z);
                target_dist = VecFx32_LengthV5(&diff_vec);
                if (target_dist < 0x2000)
                    target_dist = 0x2000;
                else if (target_dist > 0x14000)
                    target_dist = 0x14000;
            }
            G10_ProjSpawnObject(&req_main, attack_variant, target_dist);
        } else {
            spawned_obj = G10_ProjSpawnObject(&req_main, attack_variant, 0);
            if (spawned_obj) {
                base_val = OV_S32_AT(spawned_obj, 68);
                OV_S32_AT(spawned_obj, 72) = base_val + OV023_FX_MUL_I(OV_S32_AT(spawned_obj, 72) - base_val, 0x1800);
            }
        }
        break;
    }
    case 4: {
        EnemyTowerProjSlot *proj_slot = OV_PTR(EnemyTowerProjSlot *, OV023_PTR_ADD(actor_obj, 224));
        target_slot = G8NetMode_GetLocalSlot(g_EnemyTower_GameConfig);
        target_actor = PartyMgr_GetMemberActor(target_slot);
        if (!target_actor || !G8Actor_IsReadyForWarp(target_actor))
            break;
        vec3_copy(&tgt_pos_b, OV023_PTR_ADD(target_actor, 156));
        tgt_pos_b.y = ENEMY_TOWER_FX_ONE;
        G10_ProjDescInit(&req_target);
        OV_S32_AT(&req_target, 84) = attack_fx_id;
        OV_S32_AT(&req_target, 88) = OV_S32_AT(actor_obj, 12);
        OV023_VEC3_AT(&req_target, 32) = tgt_pos_b;
        OV_S32_AT(&req_target, 96) = proj_kind;
        ActorFx_ReleaseSlot(proj_slot->obj);
        proj_slot->obj = G10_ProjSpawnObject(&req_target, attack_variant, 0);
        if (proj_slot->obj)
            HandleObj_BindDestroyCb(proj_slot->obj, g_EnemyTower_MotherProjCallbackThumb, actor_obj, 0);
        proj_slot->id = target_slot;
        break;
    }
    }
}
