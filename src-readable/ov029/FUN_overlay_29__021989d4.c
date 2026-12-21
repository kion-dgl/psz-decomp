// FUN_overlay_29__021989d4 - readable. matched: src/ov029/FUN_overlay_29__021989d4.c
/* Apply a forward hoverboard boost impulse and respawn the Finjer boost trail effect. */
#define OV_SELF_021989D4
#include "psz_ov029.h"

void EnemyArca_FinjerApplyBoost(EnemyArcaFinjerActor *actor, const int *impulse_scale, const int *cooldown)
{
    if (OV029_ENUM_BOOL(g_EnemyArca_ZeroFx >= actor->boost_cooldown)) {
        EnemyArcaVec3 impulse;
        int sc_idx = OV029_SINCOS_IDX(actor->yaw);
        impulse.x = g_EnemyArca_SinCosTable[sc_idx];
        impulse.y = 0;
        impulse.z = g_EnemyArca_SinCosTable[sc_idx + 1];
        CurveSpline_ScaleVec3InPlace(&impulse, impulse_scale);
        actor->glide_vel.x += impulse.x;
        actor->glide_vel.y += impulse.y;
        actor->glide_vel.z += impulse.z;
        FieldHandleTable_ReleaseEntry(actor, actor->boost_fx_handle);
        actor->boost_fx_handle = FieldPropMgr_SpawnActor(actor, 2, 0, 0);
        EnemyArca_FinjerSyncBoostFx(actor);
        actor->boost_cooldown = *cooldown;
    }
}
