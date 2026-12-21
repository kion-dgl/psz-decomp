// FUN_overlay_19__02199d20 - readable. matched: src/ov019/FUN_overlay_19__02199d20.c
/* Step an orbiting prison orb's movement (orbiting, bouncing, wall-reflecting, or carrying a trapped player) and update its visuals. */
#define OV_SELF_02199D20
#define OV019_ARM_VEC_LEN
#include "psz_ov019.h"

void BossDarkFalz_OrbitOrbStepMotion(void *orb, void *actor)
{
    BossDarkFalzVec3 pred2, cand2a, inw2a, own2, cand2b, inw2b;
    BossDarkFalzVec3 pred4, cand4a, inw4a, orig4a, own4, cand4b, inw4b, orig4b, pos4;
    BossDarkFalzVec3 pos1, target5, vel5, turned5, pos_eff;
    BossDarkFalzVec3 diff2, diff4, fwd1, sum1, orb1, org1, delta1, sc5, pos6, pos3, sc_end, unit_end;
    int speed_rate, dist2a, dist2b, dist4a, dist4b, rad1, mag5, scale_fx, ratio_buf, pulse_cos, ratio_fx, check_flag;
    void *fx_node;

    speed_rate = OV_S32_AT(actor, 0x188);
    {
        int phase_step = OV_S32_AT(orb, 0x28) * 16;
        OV_U16_AT(orb, 0x5a) = OV_U16(phase_step + (OV_U16_AT(orb, 0x5a) + 64));
    }
    pulse_cos = (g_BossDarkFalz_SinCosTable[((OV_U16_AT(orb, 0x5a) >> 4) << 1) + 1] + DF_FX_ONE) >> 1;
    Fx32_DivPtr(&ratio_buf, &pulse_cos, &speed_rate);
    ratio_fx = ratio_buf;
    OV_U16_AT(orb, 0x58) = OV_U16((OV_U16_AT(orb, 0x58) + (ratio_fx >> 2)) + 112);

    switch (OV_S32_AT(orb, 0x24)) {
    case 2:
        OV_S32_AT(orb, 0x44) = 0;
        G10_Vec3Add(&pred2, OV_OFF_PTR(orb, 0xc), OV_OFF_PTR(orb, 0x40));
        pred2.y = 0;
        G10_Vec3Length(&dist2a, &pred2);
        check_flag = !(dist2a < g_BossDarkFalz_TuningTable[24]);
        if (DF_NEZ(check_flag)) {
            cand2a = OV_PTR_AT(BossDarkFalzVec3, orb, 0x40);
            cand2a.y = 0;
            inw2a = OV_PTR_AT(BossDarkFalzVec3, orb, 0xc);
            Math_RotateVecY(&inw2a, DF_YAW_HALF_TURN);
            inw2a.y = 0;
            if (BossDarkFalz_OrbitOrbReflectDir(orb, &cand2a, OV_OFF_PTR(orb, 0x40), &inw2a) == 1) {
                OV_PTR_AT(BossDarkFalzVec3, orb, 0x40) = cand2a;
                BossDarkFalz_OrbitOrbPlayBounceSfx(orb, actor);
            }
        } else {
            own2 = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
            own2.y = 0;
            G10_Vec3Sub(&diff2, &pred2, &own2);
            G10_Vec3Length(&dist2b, &diff2);
            check_flag = !(dist2b > g_BossDarkFalz_TuningTable[23]);
            if (DF_NEZ(check_flag)) {
                cand2b = OV_PTR_AT(BossDarkFalzVec3, orb, 0x40);
                cand2b.y = 0;
                G10_Vec3Sub(&inw2b, OV_OFF_PTR(orb, 0xc), &own2);
                inw2b.y = 0;
                if (BossDarkFalz_OrbitOrbReflectDir(orb, &cand2b, OV_OFF_PTR(orb, 0x40), &inw2b) == 1)
                    OV_PTR_AT(BossDarkFalzVec3, orb, 0x40) = cand2b;
            }
        }
        G10_Vec3AddInPlace(OV_OFF_PTR(orb, 0xc), OV_OFF_PTR(orb, 0x40));
        break;
    case 4:
        G10_Vec3Add(&pred4, OV_OFF_PTR(orb, 0xc), OV_OFF_PTR(orb, 0x40));
        pred4.y = 0;
        G10_Vec3Length(&dist4a, &pred4);
        check_flag = !(dist4a < g_BossDarkFalz_TuningTable[24]);
        if (DF_NEZ(check_flag)) {
            cand4a = OV_PTR_AT(BossDarkFalzVec3, orb, 0x40);
            cand4a.y = 0;
            inw4a = OV_PTR_AT(BossDarkFalzVec3, orb, 0xc);
            Math_RotateVecY(&inw4a, DF_YAW_HALF_TURN);
            inw4a.y = 0;
            orig4a = cand4a;
            if (BossDarkFalz_OrbitOrbReflectDir(orb, &cand4a, &orig4a, &inw4a) == 1) {
                OV_S32_AT(orb, 0x40) = cand4a.x;
                OV_S32_AT(orb, 0x48) = cand4a.z;
                BossDarkFalz_OrbitOrbPlayBounceSfx(orb, actor);
            }
        } else {
            own4 = OV_PTR_AT(BossDarkFalzVec3, actor, 0x38);
            own4.y = 0;
            G10_Vec3Sub(&diff4, &pred4, &own4);
            G10_Vec3Length(&dist4b, &diff4);
            check_flag = !(dist4b > g_BossDarkFalz_TuningTable[23]);
            if (DF_NEZ(check_flag)) {
                cand4b = OV_PTR_AT(BossDarkFalzVec3, orb, 0x40);
                cand4b.y = 0;
                G10_Vec3Sub(&inw4b, OV_OFF_PTR(orb, 0xc), &own4);
                inw4b.y = 0;
                orig4b = cand4b;
                if (BossDarkFalz_OrbitOrbReflectDir(orb, &cand4b, &orig4b, &inw4b) == 1) {
                    OV_S32_AT(orb, 0x40) = cand4b.x;
                    OV_S32_AT(orb, 0x48) = cand4b.z;
                }
            }
        }
        G10_Vec3Add(&pos4, OV_OFF_PTR(orb, 0xc), OV_OFF_PTR(orb, 0x40));
        if (OV_S32_AT(orb, 0x6c) > 8)
            OV_S32_AT(orb, 0x24) = 3;
        else {
            check_flag = !(pos4.y > g_BossDarkFalz_TuningTable[20]);
            if (DF_NEZ(check_flag)) {
                check_flag = !(OV_S32_AT(orb, 0x44) >= g_BossDarkFalz_ZeroFx);
                if (DF_NEZ(check_flag)) {
                    OV_S32_AT(orb, 0x44) = g_BossDarkFalz_TuningTable[22];
                    OV_S32_AT(orb, 0x6c)++;
                }
            }
        }
        OV_S32_AT(orb, 0x44) += g_BossDarkFalz_TuningTable[21];
        G10_Vec3AddInPlace(OV_OFF_PTR(orb, 0xc), OV_OFF_PTR(orb, 0x40));
        break;
    case 1:
        Fx32_MulToDst(&rad1, &g_BossDarkFalz_OrbOrbitRadius, &speed_rate);
        fwd1.x = 0;
        fwd1.y = 0;
        fwd1.z = DF_FX_ONE;
        CurveVec3_ScaleFx32(&pos1, &fwd1, &rad1);
        {
            unsigned short yaw_angle = OV_U16_AT(orb, 0x58);
            orb1 = pos1;
            Math_RotateVecY(&orb1, yaw_angle);
        }
        BossDarkFalz_GetForwardOffsetPos(&org1, actor);
        G10_Vec3Add(&sum1, &orb1, &org1);
        pos1 = sum1;
        pos1.y = ratio_fx + DF_FX_ONE;
        G10_Vec3Sub(&delta1, &pos1, OV_OFF_PTR(orb, 0xc));
        OV_PTR_AT(BossDarkFalzVec3, orb, 0x40) = delta1;
        OV_PTR_AT(BossDarkFalzVec3, orb, 0xc) = pos1;
        break;
    case 5: {
        void *player;
        OV_PTR_AT(BossDarkFalzVec3, orb, 0x40) = g_BossDarkFalz_ZeroVec;
        player = BossDarkFalz_ResolveWarpablePlayer(orb, G10_LocalPlayerGetId());
        if (!player)
            OV_S32_AT(orb, 0x24) = 3;
        else {
            target5.x = 0;
            target5.y = 0;
            target5.z = -DF_FX_ONE;
            vec3_copy(&vel5, OV_OFF_PTR(player, 0x9c));
            mag5 = VecFx32_LengthV5(&vel5);
            turned5.x = 0;
            turned5.y = 0;
            turned5.z = 0;
            StageActor_ClampTurnDirV5(actor, &turned5, &vel5, &target5, 192);
            CurveVec3_ScaleFx32(&sc5, &turned5, &mag5);
            OV_PTR_AT(BossDarkFalzVec3, orb, 0xc) = sc5;
            PlayerActor_TeleportVec(player, OV_OFF_PTR(orb, 0xc));
            OV_S32_AT(orb, 0x10) = ratio_fx + DF_FX_ONE;
            OV_S32_AT(orb, 0x70) = (OV_S32_AT(orb, 0x70) + 1) % 15;
            if (!OV_S32_AT(orb, 0x70))
                G9Player_SyncLocalState(player);
        }
        break;
    }
    case 6: {
        void *player;
        OV_PTR_AT(BossDarkFalzVec3, orb, 0x40) = g_BossDarkFalz_ZeroVec;
        player = BossDarkFalz_ResolveWarpablePlayer(orb, OV_S32_AT(orb, 0x2c));
        if (!player)
            OV_S32_AT(orb, 0x24) = 3;
        else {
            vec3_copy(&pos6, OV_OFF_PTR(player, 0x9c));
            OV_PTR_AT(BossDarkFalzVec3, orb, 0xc) = pos6;
            OV_S32_AT(orb, 0x10) = ratio_fx + DF_FX_ONE;
        }
        break;
    }
    case 3:
        G10_Vec3Add(&pos3, OV_OFF_PTR(orb, 0xc), OV_OFF_PTR(orb, 0x40));
        OV_PTR_AT(BossDarkFalzVec3, orb, 0xc) = pos3;
        break;
    }

    scale_fx = 0;
    switch (OV_S32_AT(orb, 0x24)) {
    case 3:
        scale_fx = OV_S32_AT(orb, 0x50) - g_BossDarkFalz_TuningTable[25];
        scale_fx = (scale_fx > 0) ? scale_fx : 0;
        check_flag = !(scale_fx > g_BossDarkFalz_ZeroFx);
        if (DF_NEZ(check_flag))
            OV_S32_AT(orb, 0x1c) = 1;
        break;
    case 5:
    case 6:
        scale_fx = OV_S32_AT(orb, 0x50) + g_BossDarkFalz_TuningTable[25];
        scale_fx = (scale_fx < 6144) ? scale_fx : 6144;
        break;
    default:
        scale_fx = OV_S32_AT(orb, 0x50) + g_BossDarkFalz_TuningTable[25];
        scale_fx = (scale_fx < DF_FX_ONE) ? scale_fx : DF_FX_ONE;
        break;
    }

    unit_end.x = DF_FX_ONE;
    unit_end.y = DF_FX_ONE;
    unit_end.z = DF_FX_ONE;
    CurveVec3_ScaleFx32(&sc_end, &unit_end, &scale_fx);
    OV_PTR_AT(BossDarkFalzVec3, orb, 0x4c) = sc_end;

    fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(orb, 0x30));
    if (fx_node) {
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = OV_PTR_AT(BossDarkFalzVec3, orb, 0x4c);
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = OV_PTR_AT(BossDarkFalzVec3, orb, 0xc);
        OV_U16_AT(fx_node, 0x6a) = OV_U16(OV_U16_AT(orb, 0x5a) * 2);
        EffectNode_RefreshTransform(fx_node);
        OV_U16_AT(fx_node, 0x68) = OV_U16(OV_U16_AT(orb, 0x58) * 2);
        EffectNode_RefreshTransform(fx_node);
    }

    fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(orb, 0x34));
    if (fx_node) {
        pos_eff = OV_PTR_AT(BossDarkFalzVec3, orb, 0xc);
        pos_eff.y = 0;
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = OV_PTR_AT(BossDarkFalzVec3, orb, 0x4c);
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = pos_eff;
    }

    OV_S32_AT(orb, 0x68)++;
}
