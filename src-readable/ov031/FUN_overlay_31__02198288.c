// FUN_overlay_31__02198288 - readable. matched: src/ov031/FUN_overlay_31__02198288.c
/* Deleting destructor for the floor pillar hazard effect. */
#define OV_SELF_02198288
#include "psz_ov031.h"

void *BossMother_PillarFxDelDtor(int *fx)
{
    int col_handle;

    fx[0] = OV031_PTR_U32(g_BossMother_PillarFxVtable);
    col_handle = fx[88];
    if (col_handle != BOSS_MOTHER_HANDLE_NONE) {
        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
        fx[88] = BOSS_MOTHER_HANDLE_NONE;
    }
    Gp4_SaveActorBaseDtor(fx);
    psz_delete(fx);
    return fx;
}
