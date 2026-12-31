// FUN_overlay_27__021997a0 - readable. matched: src/ov027/FUN_overlay_27__021997a0.c
/* Request the Armadillo roll spin to decelerate and stop at the next full turn. */
#define OV_SELF_021997A0
#include "psz_ov027.h"

void EnemyMakara_ArmadilloRequestStopRoll(EnemyMakaraArmadilloActor *actor)
{
    actor->stop_roll_req = 1;
}
