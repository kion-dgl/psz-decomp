// FUN_overlay_22__02198b10 - readable. matched: src/ov022/FUN_overlay_22__02198b10.c
/* Periodically spawn a scaled ground shockwave ripple effect at the core position. */
#define OV_SELF_02198B10
#include "psz_ov022.h"

void BossMech_CoreSpawnStepRipple(BossMechRippleObj *p, int scale) {
    if (p->timer > 0)
        p->timer--; else {
        int handle = BossMech_SubSpawnEffect(p, 27, 0, p->pos);
        BossMechVec3 vec;
        vec.y = 4096;
        vec.x = scale;
        vec.z = scale;
        BossMech_SubSetEffectScale(p, handle, &vec);
        p->timer = 10;
    }
}
