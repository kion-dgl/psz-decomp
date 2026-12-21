// FUN_overlay_24__021996f4 - readable. matched: src/ov024/FUN_overlay_24__021996f4.c
/* Handle damage on the Lion AI: count rear hits, accumulate stagger damage, and flinch. */
#define OV_SELF_021996F4
#define OV024_ARM_NORM
#define OV024_ARM_ACOS
#define OV024_ARM_ABS
#include "psz_ov024.h"

void EnemyGurhacia_LionAi_OnDamage(EnemyGurhaciaLionAi *ai_ctrl, short *damage,
                                   int *attacker_id, int reaction_kind)
{
    struct {
        EnemyGurhaciaVec3 delta;
        EnemyGurhaciaVec3 target;
    } frame;
    EnemyGurhaciaLionActor *actor;
    unsigned short desired;
    unsigned short cur_yaw;
    unsigned short ang_diff;

    if (reaction_kind != ENEMY_GURHACIA_HANDLE_NONE)
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
    actor = OV_PTR(EnemyGurhaciaLionActor *, ai_ctrl->actor);
    if (*attacker_id != actor->actor_id && G10_ActorGetWorldPos(*attacker_id, &frame.target)) {
        EnemyGurhaciaVec3 *pos = &actor->pos;
        int dz;
        int dy;
        int dx;
        cur_yaw = actor->yaw;
        dz = frame.target.z - pos->z;
        dy = frame.target.y - pos->y;
        dx = frame.target.x - actor->pos.x;
        frame.delta.y = dy;
        frame.delta.x = dx;
        frame.delta.z = dz;
        if (dx || dy || dz)
            StageVec3_NormalizeHw(&frame.delta, &frame.delta);
        desired = FX_AcosIdx(frame.delta.z);
        if (frame.delta.x < 0)
            desired = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - desired);
        ang_diff = OV_U16(desired - cur_yaw);
        if (ang_diff >= ENEMY_GURHACIA_ANGLE_HALF)
            ang_diff = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - ang_diff);
        if (ang_diff >= 14563u)
            ai_ctrl->rear_hit_count++;
    }
    ai_ctrl->damage_accum += G9Math_Abs(*damage);
    if (ai_ctrl->damage_accum > actor->max_hp / 3) {
        ai_ctrl->damage_accum = 0;
        ai_ctrl->forced_action = 2;
    }
    ai_ctrl->cooldown_frames = 0;
}
