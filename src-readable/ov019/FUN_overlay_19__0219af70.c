// FUN_overlay_19__0219af70 - readable. matched: src/ov019/FUN_overlay_19__0219af70.c
/* Deleting destructor for Dark Falz's AI controller. */
#define OV_SELF_0219AF70
#include "psz_ov019.h"

void *BossDarkFalz_AiDeletingDtor(unsigned int *ai_ctrl)
{
    void *state_obj;

    ai_ctrl[0] = OV_U32(g_BossDarkFalz_AiVtable);
    state_obj = OV_VPTR(ai_ctrl[12]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[12] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[22]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[22] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[23]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[23] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[24]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[24] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[13]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[13] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[14]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[14] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[15]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[15] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[16]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[16] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[17]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[17] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[18]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[18] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[19]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[19] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[20]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[20] = 0;
    }
    state_obj = OV_VPTR(ai_ctrl[21]);
    if (state_obj) {
        if (state_obj)
            DF_VCALL_DTOR(state_obj, 4);
        ai_ctrl[21] = 0;
    }
    StageStateHost_DtorB(ai_ctrl);
    psz_delete(ai_ctrl);
    return ai_ctrl;
}
