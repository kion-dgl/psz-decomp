// FUN_overlay_22__021981cc - readable. matched: src/ov022/FUN_overlay_22__021981cc.c
/* Transition the Humilias core to a new state (0..12), running exit and enter callbacks. */
#define OV_SELF_021981CC
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_CoreSetState(BossMechCoreStateObj *self, int state, const signed char *params) {
    if (state < 0 || state >= 13)
        return;
    BossMechCoreStateFn fn = g_BossMech_CoreStateTable[self->state].exit;
    if (fn) {
        (self->*fn)();
    }
    self->state = state;
    if (params == 0) {
        BossMech_CoreCmdInit(self->params);
        self->params[0] = (signed char)self->state;
    } else {
        self->params[0] = params[0];
        self->params[1] = params[1];
        self->params[2] = params[2];
        self->params[3] = params[3];
        self->params[4] = params[4];
        self->params[5] = params[5];
        self->params[6] = params[6];
        self->params[7] = params[7];
    }
    BossMechCoreStateFn fn2 = g_BossMech_CoreStateTable[self->state].enter;
    if (fn2) {
        (self->*fn2)();
    }
    self->prevPos = self->pos;
    self->prevRot[0] = self->rot[0];
    self->prevRot[1] = self->rot[1];
    self->prevRot[2] = self->rot[2];
    self->timer = 0;
}

#ifdef __cplusplus
}
#endif
