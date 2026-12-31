// FUN_overlay_21__0219a8c0 - readable. matched: src/ov021/FUN_overlay_21__0219a8c0.c
/* Find a living player within Octo Diablo's forward attack cone and distance band. */
#define OV_SELF_0219A8C0
#define OV_ARM_0205C9E4
#define OV_CUSTOM_FX_ZERO
#include "psz_ov021.h"
#pragma always_inline on

struct BossOctoConeVec3 {
    int x, y, z;
    inline void Set(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
};

struct BossOctoConeOwner {
    char pad0[0x44];
    unsigned short yaw;
    char pad1[0xfc - 0x46];
    BossOctoConeVec3 pos;
};

struct BossOctoConePlayer {
    char pad0[0x9c];
    BossOctoConeVec3 pos;
};

struct BossOctoConeAi {
    int vtable;
    BossOctoConeOwner *owner;
    char pad[0x8c - 8];
    int target_slot;
};

#ifdef __cplusplus
extern "C" {
#endif
static inline int BossOcto_SinIdxLocal(int idx) { return g_BossOctoDiablo_SinCosTable[(idx >> 4) * 2]; }
static inline int BossOcto_CosIdxLocal(int idx) { return g_BossOctoDiablo_SinCosTable[(idx >> 4) * 2 + 1]; }

int BossOctoDiablo_AiFindPlayerInCone(BossOctoConeAi *ai)
{
    BossOctoConeOwner *owner = ai->owner;
    BossOctoConeVec3 origin = owner->pos;
    int octant = -1;
    int slot = 0;
    int dot_limit = g_BossOctoDiablo_FxSinCosAlt[10];

    for (; slot <= 3; slot++) {
        BossOctoConePlayer *player = OV_PTR(BossOctoConePlayer *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, slot)));
        if (player && !BattlePartyActor_IsDead(player) && PlayerActor_IsActive(player)) {
            const BossOctoConeVec3 &src_pos = player->pos;
            BossOctoConeVec3 target_pos;
            target_pos.x = src_pos.x;
            target_pos.y = src_pos.y;
            target_pos.z = src_pos.z;
            BossOctoConeVec3 diff;
            G10_Vec3Sub(&diff, &target_pos, &origin);
            G8Vec3_NormalizeInPlace(&diff);
            unsigned short yaw = owner->yaw;
            int back_ang = OV_U16(yaw + BOSS_OCTO_ANGLE_HALF);
            BossOctoConeVec3 back_dir;
            back_dir.Set(BossOcto_SinIdxLocal(back_ang), 0, BossOcto_CosIdxLocal(back_ang));
            if (Arm_VecDotV5(&diff, &back_dir) > dot_limit)
                return -1;
            BossOctoConeVec3 fwd_dir;
            fwd_dir.Set(BossOcto_SinIdxLocal(yaw), 0, BossOcto_CosIdxLocal(yaw));
            BossOctoFx dot_val(Arm_VecDotV5(&diff, &fwd_dir));
            if (dot_val > g_BossOctoDiablo_FxZero) {
                ai->target_slot = slot;
                unsigned short angle = AT1_FX_Atan2Idx(diff.x, diff.z);
                octant = OV_S32(OV_U32(OV_U16(angle + BOSS_OCTO_ANGLE_OCTANT_BIAS)) >> 13) % 8;
            }
        }
    }
    return octant;
}
#ifdef __cplusplus
}
#endif
