// FUN_overlay_22__0219cb68 - readable. matched: src/ov022/FUN_overlay_22__0219cb68.c
/* Transition Chaos to a new state (0..16), running exit and enter callbacks. */
#define OV_SELF_0219CB68
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ChaosSetState(BossMechChaosStateObj *self, int state, const signed char *params) {
    if (state < 0 || state >= 17)
        return;
    BossMechChaosStateFn exit_fn = g_BossMech_ChaosStateTable[self->state].exit;
    if (exit_fn) {
        (self->*exit_fn)();
    }
    self->state = state;
    if (!params) {
        BossMech_ChaosCmdInit(self->params);
        self->params[0] = (signed char)self->state;
    } else {
        self->params[0] = params[0];
        self->params[1] = params[1];
        self->params[2] = params[2];
        self->params[3] = params[3];
    }
    BossMechChaosStateFn enter_fn = g_BossMech_ChaosStateTable[self->state].enter;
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
