// FUN_overlay_23__02199edc - readable. matched: src/ov023/FUN_overlay_23__02199edc.c
/* Construct the Mother AI host, 13 state objects, and sub-controllers. */
#define OV_SELF_02199EDC
#include "psz_ov023.h"

void *EnemyTower_MotherAiCtor(unsigned int *ai_host)
{
    void *state_obj;

    StageStateHost_CtorA(ai_host);
    ai_host[0] = OV_U32(g_EnemyTower_MotherAiVtable);
    ai_host[12] = 0;
    ai_host[13] = 0;
    ai_host[14] = 0;
    ai_host[15] = 0;
    ai_host[16] = 0;
    ai_host[17] = 0;
    ai_host[18] = 0;
    ai_host[19] = 0;
    ai_host[20] = 0;
    ai_host[21] = 0;
    ai_host[22] = 0;
    ai_host[23] = 0;
    ai_host[24] = 0;
    ai_host[29] = ENEMY_TOWER_HANDLE_NONE;
    ai_host[30] = OV_U32(g_EnemyTower_ZeroFx);
    ai_host[31] = 0;
    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyTower_MotherSpawnStateCtor(state_obj);
    ai_host[12] = OV_U32(state_obj);
    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyTower_MotherFlinchStateCtor(state_obj);
    ai_host[13] = OV_U32(state_obj);
    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyTower_MotherDeathStateCtor(state_obj);
    ai_host[14] = OV_U32(state_obj);
    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyTower_MotherIdleStateCtor(state_obj);
    ai_host[15] = OV_U32(state_obj);
    state_obj = psz_new(36);
    if (state_obj)
        state_obj = EnemyTower_MotherSweepStateCtor(state_obj);
    ai_host[16] = OV_U32(state_obj);
    state_obj = psz_new(12);
    if (state_obj)
        state_obj = EnemyTower_MotherHoverStateCtor(state_obj);
    ai_host[17] = OV_U32(state_obj);
    state_obj = psz_new(60);
    if (state_obj)
        state_obj = EnemyTower_MotherLungeStateCtor(state_obj);
    ai_host[18] = OV_U32(state_obj);
    state_obj = psz_new(28);
    if (state_obj)
        state_obj = EnemyTower_MotherShotStateCtor(state_obj);
    ai_host[19] = OV_U32(state_obj);
    state_obj = psz_new(100);
    if (state_obj)
        state_obj = EnemyTower_MotherGlideStateCtor(state_obj);
    ai_host[20] = OV_U32(state_obj);
    state_obj = psz_new(20);
    if (state_obj)
        state_obj = EnemyTower_MotherSlashStateCtor(state_obj);
    ai_host[21] = OV_U32(state_obj);
    state_obj = psz_new(24);
    if (state_obj)
        state_obj = EnemyTower_MotherWarpStateCtor(state_obj);
    ai_host[22] = OV_U32(state_obj);
    state_obj = psz_new(28);
    if (state_obj)
        state_obj = EnemyTower_MotherSpinStateCtor(state_obj);
    ai_host[23] = OV_U32(state_obj);
    state_obj = psz_new(16);
    if (state_obj)
        state_obj = EnemyTower_MotherBurstStateCtor(state_obj);
    ai_host[24] = OV_U32(state_obj);
    EnemyTower_MotherPatCtrlInit(ai_host);
    EnemyTower_MotherQueueInit(ai_host);
    return ai_host;
}
