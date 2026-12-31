// FUN_overlay_22__021a0848 - readable. matched: src/ov022/FUN_overlay_22__021a0848.c
/* Hide twin models and finish the Chaos & Mobius defeat cutscene once tracks end. */
#define OV_SELF_021A0848
#include "psz_ov022.h"

void BossMech_DefeatTwinUpdate(void *unused,unsigned char *entity,void **state)
{
    if(StageEvent_IsTrackEnding(entity,0)&&StageEvent_IsTrackEnding(entity,1)) {
        BossMech_SubSetVisible(state[14],0);
        BossMech_SubSetVisible(state[13],0);
        *OV_PTR(unsigned int *, (entity+148))|=65536;
        StageStateMachine_QueueDefault(state);
    }
}
