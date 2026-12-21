// FUN_overlay_30__0219a2c0 - readable. matched: src/ov030/FUN_overlay_30__0219a2c0.c
/* Launch Phobos's boomerang blade from an origin and yaw toward a target actor ID. */
#define OV_SELF_0219A2C0
#include "psz_ov030.h"

void EnemyShrine_PhobosBladeLaunch(EnemyShrinePhobosActor *actor, EnemyShrineVec3 *origin, unsigned int launch_yaw, int target_id)
{
    EnemyShrinePhobosBlade *blade;
    EnemyShrine_PhobosBladeRecall(actor);
    blade = actor->blade;
    blade->paused = 0;
    blade->pos = *origin;
    blade->pos.y = g_EnemyShrine_PhobosBladeParams[3];
    blade->yaw = launch_yaw;
    blade->turn_rate = 182;
    blade->speed = g_EnemyShrine_PhobosBladeParams[4];
    blade->timer = g_EnemyShrine_PhobosBladeParams[2];
    blade->target_id = target_id;
    blade->flags |= 1u;
    ModelPartList_SetPartVisible(actor, 3, 1);
    ModelPartList_SetPartOffset(actor, 3, &blade->pos);
    blade->col_handle = EffectPool_AllocSlot(actor, 3, 0, 0);
    ColliderPool_SetSlotPos(actor, blade->col_handle, &blade->pos);
    blade->effect_id = FieldPropMgr_SpawnActor(actor, 2, 1, 0);
}
