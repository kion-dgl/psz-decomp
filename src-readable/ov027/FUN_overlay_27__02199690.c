// FUN_overlay_27__02199690 - readable. matched: src/ov027/FUN_overlay_27__02199690.c
/* Advance the Armadillo roll-spin acceleration, deceleration, and model X rotation. */
#define OV_SELF_02199690
#include "psz_ov027.h"

void EnemyMakara_ArmadilloUpdateRollSpin(EnemyMakaraArmadilloActor *actor)
{
    int cur_val, next_angle;
    if (ActorSub_GetKind(actor->sub_state) == 1)
        return;
    switch (actor->roll_state) {
    case 0:
        actor->roll_speed += 455;
        if (actor->roll_speed >= 5461) {
            actor->roll_speed = 5461;
            actor->roll_state = 1;
        }
        break;
    case 1:
        if (actor->stop_roll_req)
            actor->roll_state = 2;
        break;
    case 2:
        cur_val = actor->roll_angle;
        next_angle = cur_val + actor->roll_speed;
        if (cur_val <= 65536 && next_angle >= 65536)
            actor->roll_state = 3;
        break;
    case 3:
        cur_val = actor->roll_speed - 231;
        if (cur_val < 231)
            cur_val = 231;
        actor->roll_speed = cur_val;
        cur_val = actor->roll_angle;
        next_angle = cur_val + actor->roll_speed;
        if (cur_val <= 65536 && next_angle >= 65536) {
            actor->roll_speed = 0;
            actor->roll_angle = 0;
            actor->roll_state = ENEMY_MAKARA_HANDLE_NONE;
        }
        break;
    }
    actor->roll_angle += actor->roll_speed;
    ModelPartList_SetPartRotX(actor, 0, actor->roll_angle);
}
