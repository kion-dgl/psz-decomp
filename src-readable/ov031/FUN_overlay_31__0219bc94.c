// FUN_overlay_31__0219bc94 - readable. matched: src/ov031/FUN_overlay_31__0219bc94.c
/* Destructor for the Mother Core AI controller; releases all ten owned AI states. */
#define OV_SELF_0219BC94
#include "psz_ov031.h"

void *BossMother_CoreAiDtor(void **ai)
{
    void *state;

    ai[0] = g_BossMother_CoreAiVtable;
    state = ai[21];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[21] = 0;
    }
    state = ai[20];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[20] = 0;
    }
    state = ai[19];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[19] = 0;
    }
    state = ai[18];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[18] = 0;
    }
    state = ai[17];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[17] = 0;
    }
    state = ai[16];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[16] = 0;
    }
    state = ai[15];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[15] = 0;
    }
    state = ai[14];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[14] = 0;
    }
    state = ai[13];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[13] = 0;
    }
    state = ai[12];
    if (state) {
        if (state)
            OV031_VCALL4_RELEASE(state);
        ai[12] = 0;
    }
    StageStateHost_DtorB(ai);
    return ai;
}
