// FUN_overlay_29__02198758 - readable. matched: src/ov029/FUN_overlay_29__02198758.c
/* Construct a Finjer actor and register it as leader or follower in the squad table. */
#define OV_SELF_02198758
#include "psz_ov029.h"

void *EnemyArca_FinjerCtor(EnemyArcaFinjerActor *actor, int actor_id, int species_id)
{
    struct {
        int follower_data[2];
        int leader_target;
    } reg_buf;
    void *registry;

    EnemyActor_Ctor(actor, actor_id, species_id);
    actor->vtable = OV_VPTR(OV029_PTR_U32_OFF(g_EnemyArca_FinjerActorVt));
    actor->boost_fx_handle = g_EnemyArca_InvalidFxHandle;
    actor->boost_cooldown = g_EnemyArca_ZeroFx;
    actor->glide_vel = g_EnemyArca_ZeroVec3;
    actor->is_leader = 0;
    actor->is_circling = 0;
    registry = OV_OFF_PTR(g_EnemyArca_FieldStateMgr, 116);
    if (species_id == ENEMY_ARCA_SPECIES_FINJER_R && !NetRecordTable_FindNthByKey(registry, 0, 0)) {
        reg_buf.leader_target = ENEMY_ARCA_HANDLE_NONE;
        FieldCache_InsertOrUpdate(registry, actor->actor_id, 0, &reg_buf.leader_target, 4, 0);
        actor->is_leader = 1;
    } else {
        reg_buf.follower_data[0] = 0;
        reg_buf.follower_data[1] = 0;
        FieldCache_InsertOrUpdate(registry, actor->actor_id, 1, reg_buf.follower_data, 8, 0);
    }
    return actor;
}
