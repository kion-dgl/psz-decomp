// FUN_overlay_31__02198384 - readable. matched: src/ov031/FUN_overlay_31__02198384.c
/* Update floor pillar hazard effect and submit active tech-hit parameters. */
#define OV_SELF_02198384
#include "psz_ov031.h"

int BossMother_PillarFxUpdate(int *fx)
{
    int status = EffectBase_Update(fx);

    if (!status && AuraFx_IsStateFinished(fx))
        TechHit_SubmitParams(fx[58], fx[88], fx[24], fx[65]);
    return status;
}
