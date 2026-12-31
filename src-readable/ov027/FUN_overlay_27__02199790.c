// FUN_overlay_27__02199790 - readable. matched: src/ov027/FUN_overlay_27__02199790.c
/* Begin Armadillo ball roll by resetting roll state and stop request. */
#define OV_SELF_02199790
#include "psz_ov027.h"

void EnemyMakara_ArmadilloStartRoll(EnemyMakaraArmadilloActor *actor)
{
    actor->roll_state = 0;
    actor->stop_roll_req = 0;
}
