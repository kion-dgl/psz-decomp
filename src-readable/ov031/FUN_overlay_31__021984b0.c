// FUN_overlay_31__021984b0 - readable. matched: src/ov031/FUN_overlay_31__021984b0.c
/* Destructor for the combo shockwave hazard effect; releases its 2D collider. */
#define OV_SELF_021984B0
#include "psz_ov031.h"

void *BossMother_ShockwaveFxDtor(int *fx)
{
    int col_handle;

    fx[0] = OV031_PTR_U32(g_BossMother_ShockwaveFxVtable);
    col_handle = fx[89];
    if (col_handle != BOSS_MOTHER_HANDLE_NONE) {
        ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
        fx[89] = BOSS_MOTHER_HANDLE_NONE;
    }
    Gp4_SaveActorBaseDtor(fx);
    return fx;
}
