// FUN_overlay_28__0219aeb8 - readable. matched: src/ov028/FUN_overlay_28__0219aeb8.c
/* Launch Izmaela's parabolic orb effect from joint 0 when backstep orb is armed. */
#define OV_SELF_0219AEB8
#include "psz_ov028.h"

void EnemyParu_IzmaelaLaunchOrb(EnemyParuIzmaelaActor *actor)
{
    void *model_slot;
    EnemyParuMtx43 bone_mtx;
    EnemyParuMtx33 rot_mtx;
    EnemyParuVec3 bone_origin, spawn_pos, bone_axis, launch_dir, init_vel;
    EnemyParuEffectObj *orb_fx;
    EnemyParuIzmaelaAi *ai;

    EnemyParu_IzmaelaReleaseOrbFx(actor);
    ai = OV_PTR(EnemyParuIzmaelaAi *, actor->ai_ctrl);
    if (!ai->orb_armed)
        return;
    model_slot = G9Actor_GetModelSlot(actor, 0);
    if (!model_slot)
        return;
    if (!G10_ModelGetJointTransform(model_slot, 0, &bone_mtx, &rot_mtx))
        return;
    FbMem_ZeroBytes(&bone_origin, 12);
    NITRO_V4_MtxMultVec43(&bone_origin, &bone_mtx, &bone_origin);
    vec3_copy(&spawn_pos, &bone_origin);
    bone_axis = g_EnemyParu_IzmaelaOrbBoneAxis;
    FbMtx33_MultVec(&bone_axis, &rot_mtx, &bone_axis);
    vec3_copy(&launch_dir, &bone_axis);
    launch_dir.y = 0;
    if (launch_dir.x || launch_dir.y || launch_dir.z)
        StageVec3_NormalizeHw(&launch_dir, &launch_dir);
    actor->orb_fx_handle = FieldPropMgr_SpawnActor(actor, 1, 1, 0);
    orb_fx = OV_PTR(EnemyParuEffectObj *, HandleTable_ResolveObject(actor, actor->orb_fx_handle));
    if (orb_fx) {
        orb_fx->pos = spawn_pos;
        CurveVec3_ScaleFx32(&init_vel, &launch_dir, g_EnemyParu_IzmaelaOrbParams);
        actor->orb_vel = init_vel;
        actor->orb_vel.y = g_EnemyParu_IzmaelaOrbParamsAlt.launch_y;
    }
}
