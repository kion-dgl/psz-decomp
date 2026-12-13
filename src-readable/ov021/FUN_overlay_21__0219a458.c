// FUN_overlay_21__0219a458 - readable. matched: src/ov021/FUN_overlay_21__0219a458.c
/* Choose Octo Diablo's next Phase 1 or Phase 2 attack command on the host player. */
#define OV_SELF_0219A458
#define OV_ARM_02001540
#define OV_ARM_0205C9E4
#include "psz_ov021.h"

void BossOctoDiablo_AiSelectAction(void *ai)
{
    void *owner;
    int publish, selected;
    signed char arg;
    BossOctoVec3 target, origin, delta;
    BossOctoAiCmd cmd;

    if (!OV_S32_AT(ai, 0xdc)) {
        owner = OV_VPTR_AT(ai, 4);
        arg = 0;
        publish = 1;
        if (OV_S32_AT(ai, 0xd4))
            publish = 0;
        if (OV_S8_AT(ai, 0xfc) == 2 && OV_S8_AT(ai, 0xfd)) {
            switch (OV_S8_AT(ai, 0xfd)) {
            case 6:  OV_S32_AT(ai, 0x80) = 6; break;
            case 5:  OV_S32_AT(ai, 0x80) = 5; break;
            case 11: OV_S32_AT(ai, 0x80) = 11; break;
            case 12: OV_S32_AT(ai, 0x80) = 12; break;
            case 13: OV_S32_AT(ai, 0x80) = 13; break;
            case 17: OV_S32_AT(ai, 0x80) = 17; break;
            case 3:  OV_S32_AT(ai, 0x80) = 3; break;
            case 15: OV_S32_AT(ai, 0x80) = 15; break;
            case 14: OV_S32_AT(ai, 0x80) = 14; break;
            default: OV_S32_AT(ai, 0x80) = 1; break;
            }
            arg = OV_S8_AT(ai, 0xfe);
            OV_S8_AT(ai, 0x84) = 0;
        } else if (!OV_S32_AT(ai, 0x80)) {
            OV_S32_AT(ai, 0x80) = 1;
            if (!OV_S32_AT(owner, 0xd4)) {
                if (OV_U32_AT(ai, 0xc4) > 1800) {
                    OV_S32_AT(ai, 0x8c) = BossOctoDiablo_AiPickTopAggroPlayer(ai);
                    OV_S32_AT(ai, 0x80) = 2;
                    OV_S8_AT(ai, 0x84) = 5;
                } else if (BossOctoDiablo_AiHasPlayerInRange(ai)) {
                    OV_S32_AT(ai, 0x80) = 2;
                    OV_S8_AT(ai, 0x84) = 17;
                } else if (OV_U32_AT(ai, 0xc8) > 750) {
                    OV_S32_AT(ai, 0x80) = 2;
                    OV_S8_AT(ai, 0x84) = 11;
                } else if (BossOctoDiablo_AiHasLivingPlayerInCone(ai)) {
                    OV_S32_AT(ai, 0x80) = 4;
                    arg = OV_S8(StageActor_RandRange(owner, 100));
                } else {
                    OV_S32_AT(ai, 0x8c) = BossOctoDiablo_AiPickTopAggroPlayer(ai);
                    OV_S32_AT(ai, 0x80) = 2;
                    OV_S8_AT(ai, 0x84) = 3;
                }
            } else if (OV_S32_AT(owner, 0xd4) == 1) {
                selected = BossOctoDiablo_AiFindPlayerInCone(ai);
                if (selected != -1) {
                    arg = OV_S8(selected);
                    OV_S32_AT(ai, 0x80) = 2;
                    OV_S8_AT(ai, 0x84) = 15;
                } else if (OV_U32_AT(ai, 0xcc) > OV_U32(1800 - 600 * OV_S32_AT(owner, 0x280))) {
                    OV_S32_AT(ai, 0x80) = 2;
                    OV_S8_AT(ai, 0x84) = 6;
                } else if (OV_U32_AT(ai, 0xa0) > 10 && !BossOctoDiablo_CountActiveTentacles(owner)) {
                    OV_S32_AT(ai, 0x8c) = PartyMgr_FindFarthestMember(&OV021_VEC_AT(owner, 0x38));
                    if (G10_ActorGetWorldPos(OV_S32_AT(ai, 0x8c), &target)) {
                        origin = OV021_VEC_AT(owner, 0xfc);
                        G10_Vec3Sub(&delta, &target, &origin);
                        G8Vec3_NormalizeInPlace(&delta);
                        arg = OV_S8(OV_S32(OV_U32(OV_U16(AT1_FX_Atan2Idx(delta.x, delta.z) + BOSS_OCTO_ANGLE_OCTANT_BIAS)) >> 13) % 8);
                    }
                    OV_S32_AT(ai, 0x80) = 2;
                    OV_S8_AT(ai, 0x84) = 13;
                } else if (OV_U32_AT(ai, 0xd0) > 600 && !BossOctoDiablo_CountActiveTentacles(owner)) {
                    OV_S32_AT(ai, 0x80) = 2;
                    OV_S8_AT(ai, 0x84) = 12;
                } else if (BossOctoDiablo_AiHasLivingPlayerInCone(ai)) {
                    OV_S32_AT(ai, 0x80) = 4;
                    arg = OV_S8(StageActor_RandRange(owner, 100));
                }
            }
        }
        OV_S32_AT(ai, 0xdc) = 1;
        if (publish) {
            Mem_FillZeroBytes(&cmd, 0, 8);
            cmd.target = -1;
            Mem_FillZeroBytes(&cmd, 0, 8);
            cmd.target = -1;
            cmd.state = OV_S8(OV_S32_AT(ai, 0x80));
            cmd.action = OV_S8_AT(ai, 0x84);
            cmd.arg = arg;
            cmd.zero = 0;
            cmd.target = OV_S32_AT(ai, 0x8c);
            BossOctoDiablo_SendCommandPacketA(OV_VPTR_AT(ai, 4), &cmd);
        }
    }
    if (OV_S32_AT(ai, 0xdc)) {
        if (OV_U32_AT(ai, 0xe0) > 60) {
            OV_S32_AT(ai, 0xe0) = 0;
            OV_S32_AT(ai, 0xdc) = 0;
        }
        OV_S32_AT(ai, 0xe0)++;
    }
}
