// FUN_overlay_31__02198084 - readable. matched: src/ov031/FUN_overlay_31__02198084.c
/* Update shatter debris effect: integrate damped velocity, gravity, and spin. */
#define OV_SELF_02198084
#include "psz_ov031.h"

int BossMother_DebrisFxUpdate(int *fx)
{
    int status = EffectBase_Update(fx);

    if (status == 0) {
        unsigned int active = (fx[1] == 4);
        if (active) {
            int damping;
            G10_Vec3AddInPlace(fx + 23, fx + 65);
            damping = g_BossMother_DebrisDamping;
            fx[65] = OV031_FX_MUL_I(fx[65], damping);
            fx[66] = OV031_FX_MUL_I(fx[66], damping);
            fx[67] = OV031_FX_MUL_I(fx[67], damping);
            G10_Vec3AddInPlace(fx + 65, g_BossMother_DebrisGravity);
            OV_PTR(unsigned short *, fx)[53] += 1536;
            EffectNode_RefreshTransform(fx);
        }
    }
    return status;
}
