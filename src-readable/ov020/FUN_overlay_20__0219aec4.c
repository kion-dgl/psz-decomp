// FUN_overlay_20__0219aec4 - readable. matched: src/ov020/FUN_overlay_20__0219aec4.c
/* Build the ascending takeoff spline from current position and start flight tracking. */
#define OV_SELF_0219AEC4
#include "psz_ov020.h"

void BossReyburn_TakeoffBuildSpline(unsigned char *self) {
    BossReyburnVec3 initial[2];
    BossReyburnVec3 offset1, offset2, offset3, offset4;
    BossReyburnVec3 path[5];
    unsigned char *actor = *OV_PTR(unsigned char **, (self + 4));
    const BossReyburnVec3 *pos;
    switch (*OV_PTR(int *, (self + 20))) {
    case 0:
        if (OV020_IS_NONZERO(OV_BOOL_TEST(OV_U32_AT(actor, 236) & 1))) {
            pos = (const BossReyburnVec3 *)(actor + 56);
            initial[0] = *pos;
            G10_Vec3Add(&initial[1], pos, OV020_CONST_VEC3_PTR(g_BossReyburn_TakeoffPt0));
            BossReyburn_FlightSetSplinePath(actor, initial, 2);
            BossReyburn_FlightSetSpeedImmediate(actor, 0x266);
            BossReyburn_FlightSetAccel(actor, 41);
            *OV_PTR(unsigned int *, (actor + 236)) |= 0x10;
            BossReyburn_SetAirborneFlag(actor, 1);
            *OV_PTR(int *, (self + 20)) = 1;
        }
        break;
    case 1:
        if (BossReyburn_FlightHasSplinePath(actor) == 0) {
            offset1 = OV020_CONST_VEC3(g_BossReyburn_TakeoffPtStart);
            offset2 = OV020_CONST_VEC3(g_BossReyburn_TakeoffPt1);
            offset3 = OV020_CONST_VEC3(g_BossReyburn_TakeoffPt2);
            offset4 = OV020_CONST_VEC3(g_BossReyburn_TakeoffPt3);
            if (*OV_PTR(int *, (self + 12)) == 0) {
                offset1.x = -offset1.x;
                offset2.x = -offset2.x;
                offset3.x = -offset3.x;
                offset4.x = -offset4.x;
            }
            pos = (const BossReyburnVec3 *)(actor + 56);
            path[0] = *pos;
            G10_Vec3Add(&path[1], pos, &offset1);
            G10_Vec3Add(&path[2], pos, &offset2);
            path[3] = offset3;
            path[4] = offset4;
            BossReyburn_FlightSetSplinePath(actor, path, 5);
            BossReyburn_FlightSetSpeedImmediate(actor, 0x800);
            BossReyburn_FlightSetAccel(actor, 20);
            BossReyburn_FlightSetAutoYaw(actor, 1);
            BossReyburn_FlightSetAutoPitch(actor, 1);
            *OV_PTR(int *, (self + 16)) = 1;
        }
        break;
    }
}
