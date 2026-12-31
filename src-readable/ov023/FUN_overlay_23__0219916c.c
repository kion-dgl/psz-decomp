// FUN_overlay_23__0219916c - readable. matched: src/ov023/FUN_overlay_23__0219916c.c
/* Destroy the Booma AI state host and free its memory. */
#define OV_SELF_0219916C
#include "psz_ov023.h"

void *EnemyTower_BoomaAiDeletingDtor(void **ai_host)
{
    void *state_obj;

    ai_host[0] = OV_VPTR(g_EnemyTower_BoomaAiVtable);
    state_obj = ai_host[12];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[12] = 0;
    }
    state_obj = ai_host[13];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[13] = 0;
    }
    state_obj = ai_host[14];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[14] = 0;
    }
    state_obj = ai_host[15];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[15] = 0;
    }
    state_obj = ai_host[16];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[16] = 0;
    }
    state_obj = ai_host[17];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[17] = 0;
    }
    state_obj = ai_host[18];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[18] = 0;
    }
    StageStateHost_DtorB(ai_host);
    psz_delete(ai_host);
    return ai_host;
}
