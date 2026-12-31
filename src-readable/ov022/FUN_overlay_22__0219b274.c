// FUN_overlay_22__0219b274 - readable. matched: src/ov022/FUN_overlay_22__0219b274.c
/* Transition Mobius to a new state (0..13), running exit and enter callbacks. */
#define OV_SELF_0219B274
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_MobiusSetState(BossMechMobiusStateObj *self, int state, const signed char *params) {
    if (state < 0 || state >= 14)
        return;
    BossMechMobiusStateFn exit_fn = g_BossMech_MobiusStateTable[self->state].exit;
    if (exit_fn) {
        (self->*exit_fn)();
    }
    self->state = state;
    if (!params) {
        BossMech_MobiusCmdInit(self->params);
        self->params[0] = (signed char)self->state;
    } else {
        self->params[0] = params[0];
        self->params[1] = params[1];
        self->params[2] = params[2];
        self->params[3] = params[3];
    }
    BossMechMobiusStateFn enter_fn = g_BossMech_MobiusStateTable[self->state].enter;
    if (enter_fn) {
        (self->*enter_fn)();
    }
    self->saved_pos = self->pos;
    self->saved_rot[0] = self->rot[0];
    self->saved_rot[1] = self->rot[1];
    self->saved_rot[2] = self->rot[2];
    self->timer = 0;
}

#ifdef __cplusplus
}
#endif
