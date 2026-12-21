// FUN_overlay_27__02199848 - readable. matched: src/ov027/FUN_overlay_27__02199848.c
/* Write the Armadillo AI target handle into the network sync buffer. */
#define OV_SELF_02199848
#include "psz_ov027.h"

void EnemyMakara_ArmadilloWriteSyncState(EnemyMakaraActorBase *actor, int *out_target)
{
    EnemyMakaraArmadilloAi *ai = OV_PTR(EnemyMakaraArmadilloAi *, actor->ai_ctrl);
    *out_target = ai->target_handle;
}
