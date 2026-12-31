// FUN_overlay_20__0219ced4 - readable. matched: src/ov020/FUN_overlay_20__0219ced4.c
/* Start the fire-breath windup animation and compute breath shot timing. */
#define OV_SELF_0219CED4
#include "psz_ov020.h"

void BossReyburn_FireBreathEnter(int *self) {
    int *owner = OV_PTR(int *, self[1]);
    BossReyburnFireBreathCmd *settings = (BossReyburnFireBreathCmd *)(OV_CPTR(self[2]) + 48);
    int index, value, other, delta;
    unsigned bits;
    owner[59] &= ~2;
    StageEvent_StartTrack(owner, 0, 10, 4096, 10);
    index = settings->shot_idx;
    if (index < 0 || index >= 2) settings->shot_idx = 0;
    index = settings->shot_idx;
    value = settings->mode_a[index];
    other = settings->mode_b[index];
    settings->shot_idx = index + 1;
    self[7] = value > 0;
    if (value > 0) bits = SoftFloat_Mul(0x3f000000, SoftFloat_FromInt((unsigned)value << 12));
    else bits = SoftFloat_Div(SoftFloat_FromInt((unsigned)value << 12), 0x3f000000);
    delta = G8EnemyActor_GetSpeed(owner);
    self[4] = AT1_FX_Div(SoftFloat_ToInt(bits), delta) >> 12;
    self[5] = other;
    self[6] = 0;
    self[8] = 0;
    self[3] = 0;
    self[9] = settings->target_id;
}
