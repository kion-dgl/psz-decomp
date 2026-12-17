// FUN_overlay_31__02199dd8 - readable. matched: src/ov031/FUN_overlay_31__02199dd8.c
/* Fire a directional crescent wave projectile with a 2D circular hazard collider. */
#define OV_SELF_02199DD8
#include "psz_ov031.h"

void BossMother_BladeFireWave(BossMotherBladeActor *blade, unsigned short yaw_offset)
{
    int req[25];
    BossMotherVec3 origin, ahead;
    int col_work[13], hit_cfg[3];
    BossMotherColShape9 shape;
    int extra_cfg[2], center[2];
    unsigned short fire_yaw, *sub_res;
    unsigned char *proj;
    signed char **species;
    int slot, sin_idx, idx;

    origin = blade->pos;
    origin.y += g_BossMother_BladeParams[4];
    fire_yaw = OV_U16(yaw_offset + blade->yaw);
    G10_ProjDescInit(req);
    req[21] = 49;
    req[22] = blade->actor_id;
    OV_PTR_AT(BossMotherVec3, req, 0x20) = origin;
    OV_U16_AT(req, 0x3a) = fire_yaw;
    G10_ProjSpawnObject(req, 0, 3);
    ahead = origin;
    sin_idx = OV031_SINCOS_IDX_SHL(fire_yaw);
    ahead.x += g_BossMother_SinCosTable[sin_idx];
    ahead.z += g_BossMother_SinCosTable[sin_idx + 1];
    OV_PTR_AT(BossMotherVec3, req, 0x20) = ahead;
    req[21] = 56;
    if (OV031_BOOL_EQ1(blade->phase_flags & 1))
        req[24] = 3;
    else
        req[24] = 2;
    species = blade->species_info;
    sub_res = OV_PTR(unsigned short *, EnemyResourceCache_GetSubResource(g_BossMother_EnemyResCache, (*species)[0], 2));
    OV_PTR(unsigned short *, req)[0] = sub_res[0];
    OV_PTR(unsigned short *, req)[1] = sub_res[1];
    for (idx = 0; idx < 5; idx++)
        OV_PTR(unsigned short *, req)[idx + 2] = sub_res[idx + 2];
    EffectSpawnReq_BindKind(req, 56);
    req[23] >>= 1;
    slot = HandleTable_FindFreeSlot(blade);
    if (slot != BOSS_MOTHER_HANDLE_NONE) {
        proj = OV_PTR(unsigned char *, G9Effect_SpawnProjectileEx(req, 7));
        if (proj) {
            OV_S32_AT(proj, 0xac) = 0;
            center[0] = origin.x;
            center[1] = origin.z;
            ColCircle_Init(&shape, center, 0x2000);
            Col2DQueryWork_Reset(col_work);
            col_work[3] = shape.head;
            *OV_PTR(BossMotherColBody8 *, &col_work[4]) = shape.body;
            col_work[2] = BOSS_MOTHER_FX_ONE;
            Col2D_OnNullNotify(col_work, 8);
            hit_cfg[2] = 0;
            hit_cfg[0] = 2;
            extra_cfg[0] = 0;
            hit_cfg[1] = 1;
            extra_cfg[1] = blade->actor_id;
            G9Effect_RegisterHazardVol(proj, col_work, hit_cfg, extra_cfg);
            HandleTable_BindSlot(blade, proj, slot, 0);
        }
    }
}
