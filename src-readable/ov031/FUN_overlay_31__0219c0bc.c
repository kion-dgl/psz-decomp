// FUN_overlay_31__0219c0bc - readable. matched: src/ov031/FUN_overlay_31__0219c0bc.c
/* Initialize meteor reticle effect from request and apply default scale if unflagged. */
#define OV_SELF_0219C0BC
#include "psz_ov031.h"

void BossMother_ReticleFxSetup(unsigned int *fx, void *request)
{
    AuraFx_InitFromRequest(fx, request, 0);
    if (!(fx[57] & 0x800000))
        fx[19] = 0x99a;
}
