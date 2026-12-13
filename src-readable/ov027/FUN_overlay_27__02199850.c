// FUN_overlay_27__02199850 - readable. matched: src/ov027/FUN_overlay_27__02199850.c
/* Apply a received network sync target handle to the Armadillo AI controller. */
#define OV_SELF_02199850
#include "psz_ov027.h"

int EnemyMakara_ArmadilloApplySyncState(EnemyMakaraActorBase *actor, const int *sync_record)
{
    return EnemyMakara_ArmadilloAiSetSyncedTarget(actor->ai_ctrl, sync_record[0]);
}
