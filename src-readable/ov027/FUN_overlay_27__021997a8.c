// FUN_overlay_27__021997a8 - readable. matched: src/ov027/FUN_overlay_27__021997a8.c
/* Return nonzero while the Armadillo is currently in a rolling spin state. */
#define OV_SELF_021997A8
#include "psz_ov027.h"

int EnemyMakara_ArmadilloIsRolling(EnemyMakaraArmadilloActor *actor)
{
    return OV_U32(actor->roll_state) != ENEMY_MAKARA_HANDLE_NONE_U;
}
