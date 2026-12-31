// FUN_overlay_23__021990d8 - readable. matched: src/ov023/FUN_overlay_23__021990d8.c
/* Release the 7 Booma AI state objects and run the base destructor. */
#define OV_SELF_021990D8
#include "psz_ov023.h"

void *EnemyTower_BoomaAiDtor(void **ai_host)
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
    return ai_host;
}
