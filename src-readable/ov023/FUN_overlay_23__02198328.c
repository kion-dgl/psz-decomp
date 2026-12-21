// FUN_overlay_23__02198328 - readable. matched: src/ov023/FUN_overlay_23__02198328.c
/* Update Rappy targeting and queue the roam state when idle. */
#define OV_SELF_02198328
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_RappyAiUpdate(unsigned int *ai_host)
{
    EnemyTower_RappyAiSelectTarget(ai_host);
    int is_default_state = OV_BOOL_TEST(ai_host[2] == ai_host[4]);
    if (is_default_state)
        StageStateMachine_QueueNext(ai_host, ai_host[20]);
}

#ifdef __cplusplus
}
#endif
