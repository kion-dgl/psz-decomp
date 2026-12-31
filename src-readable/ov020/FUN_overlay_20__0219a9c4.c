// FUN_overlay_20__0219a9c4 - readable. matched: src/ov020/FUN_overlay_20__0219a9c4.c
/* Wait for the intro flight spline to complete, then restore flags and finish the state. */
#define OV_SELF_0219A9C4
#include "psz_ov020.h"

void BossReyburn_IntroFlyUpdate(void **p) {void *c=p[1];if(!BossReyburn_FlightHasSplinePath(c)){BossReyburn_FlightSetAutoYaw(c,0);BossReyburn_FlightSetAutoPitch(c,0);BossReyburn_FlightSetAutoRoll(c,0);StageStateMachine_QueueDefault(p[2]);}}
