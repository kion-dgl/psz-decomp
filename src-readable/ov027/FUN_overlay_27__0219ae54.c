// FUN_overlay_27__0219ae54 - readable. matched: src/ov027/FUN_overlay_27__0219ae54.c
/* Enter the Bat spawn state: play spawn track 0 and disable collider. */
#define OV_SELF_0219AE54
#include "psz_ov027.h"

void EnemyMakara_BatSpawnEnter(EnemyMakaraStateBase *state)
{
    void *actor = state->actor;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_MAKARA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
