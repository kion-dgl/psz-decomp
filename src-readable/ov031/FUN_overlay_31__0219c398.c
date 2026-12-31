// FUN_overlay_31__0219c398 - readable. matched: src/ov031/FUN_overlay_31__0219c398.c
/* Destructor for the ground impact blast effect; releases its 2D collider. */
#define OV_SELF_0219C398
#include "psz_ov031.h"

void *BossMother_BlastFxDtor(int *fx)
{
    int col_handle;

    fx[0] = OV031_PTR_U32(g_BossMother_BlastFxVtable);
    col_handle = fx[87];
    if (col_handle != BOSS_MOTHER_HANDLE_NONE) {
        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
        fx[87] = BOSS_MOTHER_HANDLE_NONE;
    }
    Gp4_SaveActorBaseDtor(fx);
    return fx;
}
