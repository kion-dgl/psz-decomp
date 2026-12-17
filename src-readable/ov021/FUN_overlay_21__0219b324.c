// FUN_overlay_21__0219b324 - readable. matched: src/ov021/FUN_overlay_21__0219b324.c
/* Pick the closest living player target for a tentacle sub-controller. */
#define OV_SELF_0219B324
#include "psz_ov021.h"

typedef struct {
    unsigned char pad0[0x45];
    signed char type;
    unsigned char pad1[0x9c - 0x46];
    BossOctoVec3 pos;
    unsigned char pad2[0x14e - 0xa8];
    unsigned short hp;
} Entity;

void BossOctoDiablo_TentacleSelectTarget(unsigned char *p) {
    BossOctoVec3 origin;
    BossOctoVec3 position;
    BossOctoVec3 delta;
    int best;
    signed char bestType;
    unsigned short bestHealth;
    int i;

    origin = OV021_VEC_AT(OV_PTR_AT(unsigned char *, p, 4), 0xfc);
    best = -1;
    bestHealth = 0;
    bestType = 0;
    for (i = 0; i <= 3; i++) {
        Entity *entity = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, i));
        if (entity && !BattlePartyActor_IsDead(entity) && PlayerActor_IsActive(entity)) {
            unsigned short center;
            unsigned short difference;
            int side;
            int mode;
            BossOctoVec3 *vp = &entity->pos;
            position.x = vp->x;
            position.y = vp->y;
            position.z = vp->z;
            G10_Vec3Sub(&delta, &position, &origin);
            center = (unsigned short)(OV_U16_AT(OV_PTR_AT(unsigned char *, p, 4), 0x108) + OV_U16_AT(p, 0x4e));
            difference = (unsigned short)(center - AT1_FX_Atan2Idx(delta.x, delta.z));
            side = 0;
            if (difference >= 0x8000) {
                difference = (unsigned short)(0x10000 - difference);
                side = 1;
            }
            mode = OV_S32_AT(p, 0x20);
            if (mode) {
                if (mode == 1 && side) continue;
                if (mode == 2 && side == 0) continue;
            }
            if (difference >= (OV_U16_AT(p, 0x54) >> 1)) continue;
            {
                signed char type = entity->type;
                unsigned short hp = entity->hp;
                if (best == -1 || (type == 1 && bestType == 0) || (type == bestType && hp < bestHealth)) {
                    bestType = type;
                    bestHealth = hp;
                    best = i;
                }
            }
        }
    }
    OV_S32_AT(p, 0x7c) = best;
}
