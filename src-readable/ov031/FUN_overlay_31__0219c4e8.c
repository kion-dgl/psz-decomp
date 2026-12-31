// FUN_overlay_31__0219c4e8 - readable. matched: src/ov031/FUN_overlay_31__0219c4e8.c
/* Update ground impact blast effect: submit tech hit and release collider after 12288. */
#define OV_SELF_0219C4E8
#include "psz_ov031.h"

int BossMother_BlastFxUpdate(int *fx)
{
    int status = EffectBase_Update(fx);
    int col_handle;

    if (!status && AuraFx_IsStateFinished(fx)) {
        TechHit_SubmitParams(fx[58], fx[87], fx[24], 1);
        if (fx[37] > 12288) {
            col_handle = fx[87];
            if (col_handle != BOSS_MOTHER_HANDLE_NONE) {
                ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
                fx[87] = BOSS_MOTHER_HANDLE_NONE;
            }
        }
    }
    return status;
}
