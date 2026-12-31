// FUN_overlay_23__0219a208 - readable. matched: src/ov023/FUN_overlay_23__0219a208.c
/* Destroy the Mother AI state host and free its memory. */
#define OV_SELF_0219A208
#include "psz_ov023.h"

void *EnemyTower_MotherAiDeletingDtor(unsigned int *ai_host)
{
    void *state_obj;

    ai_host[0] = OV_U32(g_EnemyTower_MotherAiVtable);
    EnemyTower_MotherQueueDtor(ai_host);
    EnemyTower_MotherPatCtrlDtor(ai_host);
    state_obj = OV_VPTR(ai_host[24]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[24] = 0;
    }
    state_obj = OV_VPTR(ai_host[23]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[23] = 0;
    }
    state_obj = OV_VPTR(ai_host[22]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[22] = 0;
    }
    state_obj = OV_VPTR(ai_host[21]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[21] = 0;
    }
    state_obj = OV_VPTR(ai_host[20]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[20] = 0;
    }
    state_obj = OV_VPTR(ai_host[19]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[19] = 0;
    }
    state_obj = OV_VPTR(ai_host[18]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[18] = 0;
    }
    state_obj = OV_VPTR(ai_host[17]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[17] = 0;
    }
    state_obj = OV_VPTR(ai_host[16]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[16] = 0;
    }
    state_obj = OV_VPTR(ai_host[15]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[15] = 0;
    }
    state_obj = OV_VPTR(ai_host[14]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[14] = 0;
    }
    state_obj = OV_VPTR(ai_host[13]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[13] = 0;
    }
    state_obj = OV_VPTR(ai_host[12]);
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[12] = 0;
    }
    StageStateHost_DtorB(ai_host);
    psz_delete(ai_host);
    return ai_host;
}
