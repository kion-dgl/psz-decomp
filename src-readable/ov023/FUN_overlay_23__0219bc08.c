// FUN_overlay_23__0219bc08 - readable. matched: src/ov023/FUN_overlay_23__0219bc08.c
/* Invoke the exit callback for the active Mother pattern sub-state. */
#define OV_SELF_0219BC08
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherPatCtrlDtor(EnemyTowerPatExitObj *pat_ctrl)
{
    int is_active = OV_BOOL_TEST(pat_ctrl->state != -1);

    if (is_active) {
        EnemyTowerPatExitFn exit_cb = g_EnemyTower_MotherPatExitTable[pat_ctrl->state].exit;
        (pat_ctrl->*exit_cb)();
        pat_ctrl->prev = -1;
        pat_ctrl->state = -1;
    }
}

#ifdef __cplusplus
}
#endif
