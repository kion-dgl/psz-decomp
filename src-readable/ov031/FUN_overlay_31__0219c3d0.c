// FUN_overlay_31__0219c3d0 - readable. matched: src/ov031/FUN_overlay_31__0219c3d0.c
/* Deleting destructor for the ground impact blast effect. */
#define OV_SELF_0219C3D0
#include "psz_ov031.h"

void *BossMother_BlastFxDelDtor(int *fx)
{
    int col_handle;

    fx[0] = OV031_PTR_U32(g_BossMother_BlastFxVtable);
    col_handle = fx[87];
    if (col_handle != BOSS_MOTHER_HANDLE_NONE) {
        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
        fx[87] = BOSS_MOTHER_HANDLE_NONE;
    }
    Gp4_SaveActorBaseDtor(fx);
    psz_delete(fx);
    return fx;
}
