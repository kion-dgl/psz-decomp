// FUN_overlay_20__0219a2a4 - readable. matched: src/ov020/FUN_overlay_20__0219a2a4.c
/* Queue the death state and lock out further BossReyburn AI transitions. */
#define OV_SELF_0219A2A4
#include "psz_ov020.h"

void BossReyburn_AiTriggerDeath(unsigned int *p) { StageStateMachine_QueueNext(p,p[54]); p[11]|=1; }
