// FUN_overlay_31__02198528 - readable. matched: src/ov031/FUN_overlay_31__02198528.c
/* Initialize combo shockwave effect and prepare its 2D bounding-box hazard shape. */
#define OV_SELF_02198528
#include "psz_ov031.h"

void BossMother_ShockwaveFxSetup(int *fx, void *request)
{
    int lower[2];
    int upper[2];

    AuraFx_InitFromRequest(fx, request, 0);
    lower[0] = fx[23] - 24576;
    lower[1] = fx[25] - 24576;
    upper[0] = fx[23] + 24576;
    upper[1] = fx[25] + 24576;
    Col2DSegment_Init(fx + 67, lower, upper);
    Col2DQueryWork_Reset(fx + 76);
    G9ColShape_Copy(fx + 79, fx + 67);
    fx[78] = BOSS_MOTHER_FX_ONE;
    fx[89] = BOSS_MOTHER_HANDLE_NONE;
}
