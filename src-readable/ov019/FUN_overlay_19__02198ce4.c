// FUN_overlay_19__02198ce4 - readable. matched: src/ov019/FUN_overlay_19__02198ce4.c
/* Construct an arcing Dark Falz meteor projectile using speed and loft curves selected by volley index. */
#define OV_SELF_02198CE4
#include "psz_ov019.h"

typedef struct BossDarkFalzMeteorCurves {
    int vertical[3];
    int speed[3];
} BossDarkFalzMeteorCurves;

void *BossDarkFalz_MeteorCtor(int *meteor, void *spawn_pos, unsigned int yaw_angle, int volley_idx)
{
    BossDarkFalzMeteorCurves curves;
    const int *tuning = g_BossDarkFalz_TuningTable;
    int tier_idx;

    BossDarkFalz_SubObjBaseCtor(meteor);
    meteor[0] = OV_S32(g_BossDarkFalz_MeteorVtable);
    meteor[12] = -1;
    meteor[13] = -1;
    meteor[14] = g_BossDarkFalz_InvalidCollider;
    vec3_set(meteor + 15, 0, 0, 0);
    meteor[18] = 0;
    curves.speed[0] = tuning[0];
    curves.speed[1] = tuning[7];
    curves.speed[2] = tuning[4];
    curves.vertical[0] = tuning[2];
    curves.vertical[1] = tuning[6];
    curves.vertical[2] = tuning[3];
    tier_idx = volley_idx % 3;
    meteor[18] = curves.speed[tier_idx];
    OV_PTR_AT(BossDarkFalzVec3, meteor, 12) = OV_PTR_AT(BossDarkFalzVec3, spawn_pos, 0);
    meteor[17] = DF_FX_ONE;
    Math_RotateVecY(meteor + 15, yaw_angle);
    G8Vec3_ScaleByFx(meteor + 15, meteor + 18);
    meteor[16] = curves.vertical[tier_idx];
    return meteor;
}
