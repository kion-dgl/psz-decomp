// FUN_overlay_24__02199144 - readable. matched: src/ov024/FUN_overlay_24__02199144.c
/* Apply a synced target ID from a network buffer to the Lion AI controller. */
#define OV_SELF_02199144
#include "psz_ov024.h"

int EnemyGurhacia_LionActor_ReadSyncTarget(EnemyGurhaciaLionActor *actor, const int *in_target)
{
    return EnemyGurhacia_LionAi_SetSyncedTarget(actor->ai_ctrl, in_target[0]);
}
