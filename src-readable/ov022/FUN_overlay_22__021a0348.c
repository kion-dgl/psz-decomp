// FUN_overlay_22__021a0348 - readable. matched: src/ov022/FUN_overlay_22__021a0348.c
/* Queue the defeat phase state and set the boss defeated flag bit. */
#define OV_SELF_021A0348
#include "psz_ov022.h"

void BossMech_CtrlTriggerDefeat(unsigned int *self)
{
    StageStateMachine_QueueNext(self,self[26]);
    self[11]|=1;
}
