// FUN_overlay_29__02199afc - readable. matched: src/ov029/FUN_overlay_29__02199afc.c
/* Broadcast Akorse's current squad command unless panic-death is already latched. */
#define OV_SELF_02199AFC
#include "psz_ov029.h"

void EnemyArca_KorseAiBroadcastOrder(EnemyArcaKorseAi *ai, int command)
{
    EnemyArcaKorseActor *actor = OV_PTR(EnemyArcaKorseActor *, ai->actor);
    if (actor->is_leader && g_EnemyArca_KorseOrder.command != 5)
        g_EnemyArca_KorseOrder.command = command;
}
