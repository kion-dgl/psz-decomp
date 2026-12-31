// FUN_overlay_19__0219ac38 - readable. matched: src/ov019/FUN_overlay_19__0219ac38.c
/* Construct Dark Falz's AI controller, allocating all 13 combat/movement state handlers and clearing command buffers. */
#define OV_SELF_0219AC38
#include "psz_ov019.h"

void *BossDarkFalz_AiCtor(unsigned int *ai_ctrl)
{
    void *state_obj;

    StageStateHost_CtorA(ai_ctrl);
    ai_ctrl[0] = OV_U32(g_BossDarkFalz_AiVtable);
    ai_ctrl[12] = 0;
    ai_ctrl[13] = 0;
    ai_ctrl[14] = 0;
    ai_ctrl[15] = 0;
    ai_ctrl[16] = 0;
    ai_ctrl[17] = 0;
    ai_ctrl[18] = 0;
    ai_ctrl[19] = 0;
    ai_ctrl[20] = 0;
    ai_ctrl[21] = 0;
    ai_ctrl[22] = 0;
    ai_ctrl[23] = 0;
    ai_ctrl[24] = 0;
    BossDarkFalz_ActionCmdInit(ai_ctrl + 25);
    BossDarkFalz_ActionCmdInit(ai_ctrl + 28);
    BossDarkFalz_ActionCmdInitWithVariant(ai_ctrl + 31);
    ai_ctrl[34] = 0;
    ai_ctrl[35] = 0;
    ai_ctrl[36] = 0;
    ai_ctrl[37] = 0;
    ai_ctrl[38] = 0;

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = BossDarkFalz_SpawnStateCtor(state_obj);
    ai_ctrl[12] = OV_U32(state_obj);

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = BossDarkFalz_CrystalSummonStateCtor(state_obj);
    ai_ctrl[22] = OV_U32(state_obj);

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = BossDarkFalz_CrystalLaserStateCtor(state_obj);
    ai_ctrl[23] = OV_U32(state_obj);

    state_obj = psz_new(12);
    if (state_obj)
        state_obj = BossDarkFalz_NullStateCtor(state_obj);
    ai_ctrl[24] = OV_U32(state_obj);

    state_obj = psz_new(12);
    if (state_obj)
        state_obj = BossDarkFalz_FlinchStateCtor(state_obj);
    ai_ctrl[13] = OV_U32(state_obj);

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = BossDarkFalz_DeathStateCtor(state_obj);
    ai_ctrl[14] = OV_U32(state_obj);

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = BossDarkFalz_OrbMeteorStateCtor(state_obj);
    ai_ctrl[15] = OV_U32(state_obj);

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = BossDarkFalz_AltShiftStateCtor(state_obj);
    ai_ctrl[16] = OV_U32(state_obj);

    state_obj = psz_new(36);
    if (state_obj)
        state_obj = BossDarkFalz_AerialSwoopStateCtor(state_obj);
    ai_ctrl[17] = OV_U32(state_obj);

    state_obj = psz_new(20);
    if (state_obj)
        state_obj = BossDarkFalz_MegaBeamStateCtor(state_obj);
    ai_ctrl[18] = OV_U32(state_obj);

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = BossDarkFalz_GroundPillarStateCtor(state_obj);
    ai_ctrl[19] = OV_U32(state_obj);

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = BossDarkFalz_IdleStateCtor(state_obj);
    ai_ctrl[20] = OV_U32(state_obj);

    state_obj = psz_new(16);
    if (state_obj)
        state_obj = BossDarkFalz_PursueStateCtor(state_obj);
    ai_ctrl[21] = OV_U32(state_obj);

    BossDarkFalz_ActionCmdClear(ai_ctrl + 25);
    BossDarkFalz_ActionCmdClear(ai_ctrl + 28);
    return ai_ctrl;
}
