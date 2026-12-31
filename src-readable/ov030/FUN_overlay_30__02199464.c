// FUN_overlay_30__02199464 - readable. matched: src/ov030/FUN_overlay_30__02199464.c
/* Enter Eulad spawn state: start spawn track 0 and disable collider slot 0. */
#define OV_SELF_02199464
#include "psz_ov030.h"

void EnemyShrine_EuladSpawnEnter(EnemyShrineStateBase *state)
{
    EnemyShrineActor *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_SHRINE_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
