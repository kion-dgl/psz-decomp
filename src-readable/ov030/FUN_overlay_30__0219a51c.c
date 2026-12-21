// FUN_overlay_30__0219a51c - readable. matched: src/ov030/FUN_overlay_30__0219a51c.c
/* Enter Phobos slash state: start slash track 5. */
#define OV_SELF_0219A51C
#include "psz_ov030.h"

void EnemyShrine_PhobosSlashEnter(EnemyShrineStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 5, ENEMY_SHRINE_FX_ONE, 0);
}
