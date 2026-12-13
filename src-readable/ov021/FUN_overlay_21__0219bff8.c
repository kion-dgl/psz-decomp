// FUN_overlay_21__0219bff8 - readable. matched: src/ov021/FUN_overlay_21__0219bff8.c
/* Initialize the tentacle sweep angle, reset sub-step, and start the sweep track. */
#define OV_SELF_0219BFF8
#include "psz_ov021.h"

typedef struct BossOctoSweepParent {
    int pad0[10];
    int track_slot;
    char pad1[0x26];
    short yaw_speed;
    char pad2[8];
    int active_flag;
} BossOctoSweepParent;

typedef struct BossOctoSweepState {
    int vtable;
    void *owner;
    BossOctoSweepParent *controller;
    int sub_step;
    int track_slot;
    int pad[2];
    BossOctoVec3Arr start_pos;
    BossOctoVec3Arr end_pos;
} BossOctoSweepState;

void BossOctoDiablo_TentState04SweepEnter(BossOctoSweepState *state)
{
    void *owner = state->owner;
    BossOctoSweepParent *controller = state->controller;

    state->track_slot = controller->track_slot;
    state->start_pos = OV021_ZERO_VEC_ARR;
    state->end_pos = OV021_ZERO_VEC_ARR;
    controller->yaw_speed = 0;
    controller->active_flag = 0;
    StageEvent_StartTrack(owner, state->track_slot, 28, 4096, 10);
    state->sub_step = 0;
}
