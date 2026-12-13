// FUN_overlay_31__0219c304 - readable. matched: src/ov031/FUN_overlay_31__0219c304.c
/* Update falling meteor projectile effect by advancing position along its velocity. */
#define OV_SELF_0219C304
#include "psz_ov031.h"

int BossMother_MeteorFxUpdate(char *fx)
{
    int status = EffectBase_Update(fx);

    if (!status && AuraFx_IsStateFinished(fx))
        G10_Vec3AddInPlace(OV_OFF_PTR(fx, 92), OV_OFF_PTR(fx, 260));
    return status;
}
