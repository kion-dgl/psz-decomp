// FUN_overlay_31__021982c8 - readable. matched: src/ov031/FUN_overlay_31__021982c8.c
/* Initialize floor pillar effect and register its 2D segment hazard collider. */
#define OV_SELF_021982C8
#include "psz_ov031.h"

void BossMother_PillarFxSetup(int *fx, void *request)
{
    BossMotherPillarSetupFrame frame;

    AuraFx_InitFromRequest(fx, request, 0);
    frame.lower[0] = fx[23] - BOSS_MOTHER_FX_TWO;
    frame.lower[1] = fx[25] - BOSS_MOTHER_FX_TWO;
    frame.upper[0] = fx[23] + BOSS_MOTHER_FX_TWO;
    frame.upper[1] = fx[25] + BOSS_MOTHER_FX_TWO;
    Col2DSegment_Init(fx + 66, frame.lower, frame.upper);
    Col2DQueryWork_Reset(fx + 75);
    G9ColShape_Copy(fx + 78, fx + 66);
    fx[77] = BOSS_MOTHER_FX_ONE;
    Col2D_OnNullNotify(fx + 75, 8);
    fx[88] = BOSS_MOTHER_HANDLE_NONE;
    frame.mask = g_BossMother_PillarColMask;
    FbMem_ZeroBytes(frame.payload, 8);
    frame.payload[1] = fx[58];
    fx[88] = Col2DMgr_RegisterObject(ColliderMgr_GetInstance(), fx + 75, 1, &frame.mask, frame.payload);
    Col2D_SetSlotGroup(ColliderMgr_GetInstance(), fx[88], 0);
}
