// FUN_overlay_20__02198898 - readable. matched: src/ov020/FUN_overlay_20__02198898.c
/* Step along the active flight spline, updating forward speed and clamped velocity. */
#define OV_SELF_02198898
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_FlightUpdateVelocity(char *self) {
    BossReyburnVec3Arr pt, v1, v3, vel, v4, v2;
    int diff, dt, step_dist, turn_rate, abs_diff;
    char *state = *OV_PTR(char **, (self + 212));
    int *cur, *tgt;
    if (*OV_PTR(void **, (state + 4)) == 0) return;
    cur = OV_PTR(int *, (state + 40));
    tgt = OV_PTR(int *, (state + 36));
    if ((*cur != *tgt ? 1 : 0)) {
        if (!(g_BossReyburn_FlightInitGuard & 1)) {
            g_BossReyburn_FlightParams[0] = 0x19a;
            g_BossReyburn_FlightInitGuard |= 1;
        }
        diff = *tgt - *cur;
        Fx32_AbsToDst(&abs_diff, &diff);
        if ((abs_diff < g_BossReyburn_FlightParams[0] ? 1 : 0))
            *cur = *tgt;
        else {
            if ((diff >= g_BossReyburn_ZeroFx ? 1 : 0))
                *cur += g_BossReyburn_FlightParams[0];
            else
                *cur -= g_BossReyburn_FlightParams[0];
        }
    }
    dt = G8EnemyActor_GetSpeed(self);
    Fx32_MulToDst(&step_dist, OV_PTR(int *, (*OV_PTR(char **, (self + 212)) + 40)), &dt);
    Fx32_MulToDst(&turn_rate, OV_PTR(int *, (*OV_PTR(char **, (self + 212)) + 44)), &dt);
    state = *OV_PTR(char **, (self + 212));
    {
        int limit = *OV_PTR(int *, (*OV_PTR(char **, (state + 4)) + 40));
        *OV_PTR(int *, (state + 8)) += step_dist;
        if ((*OV_PTR(int *, (state + 8)) >= limit ? 1 : 0))
            BossReyburn_FlightClearSplinePath(self); else {
            state = *OV_PTR(char **, (self + 212));
            CurveSpline_SampleVec3(*OV_PTR(void **, (state + 4)), &pt, OV_PTR(int *, (state + 8)));
            G10_Vec3Sub(&v1, &pt, (BossReyburnVec3Arr *)(state + 52));
            v2 = v1;
            v3 = v2;
            v3 = v2;
            v4 = v3;
            G8Vec3_NormalizeInPlace(&v4);
            CurveSpline_ScaleVec3InPlace(&v3, &turn_rate);
            vel = *(BossReyburnVec3Arr *)(*OV_PTR(char **, (self + 212)) + 12);
            G10_Vec3AddInPlace(&vel, &v3);
            if ((VecFx32_LengthV5(&vel) > step_dist ? 1 : 0)) {
                G8Vec3_NormalizeInPlace(&vel);
                CurveSpline_ScaleVec3InPlace(&vel, &step_dist);
            }
            *(BossReyburnVec3Arr *)(*OV_PTR(char **, (self + 212)) + 12) = vel;
        }
    }
}

#ifdef __cplusplus
}
#endif
