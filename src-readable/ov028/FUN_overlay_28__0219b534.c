// FUN_overlay_28__0219b534 - readable. matched: src/ov028/FUN_overlay_28__0219b534.c
/* Decrement Izmaela's ranged-shot quota or refill it from quest difficulty. */
#define OV_SELF_0219B534
#include "psz_ov028.h"

int EnemyParu_IzmaelaAiCheckShotQuota(EnemyParuIzmaelaAi *ai)
{
    if (!ai->shot_quota) {
        switch (StageQuest_GetDifficulty(ai->actor)) {
        case 0:
            ai->shot_quota = 1;
            break;
        case 1:
            ai->shot_quota = StageActor_RandRange(ai->actor, 2) + 1;
            break;
        case 2:
            ai->shot_quota = StageActor_RandRange(ai->actor, 2) + 2;
            break;
        default:
            ai->shot_quota = 10;
            break;
        }
    } else
        ai->shot_quota--;
    return ai->shot_quota != 0;
}
