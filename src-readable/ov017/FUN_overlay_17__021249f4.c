// FUN_overlay_17__021249f4 - readable. matched: src/ov017/FUN_overlay_17__021249f4.c
/* Script command StartQuake(power): start screen shake with the popped intensity value. */
#define OV_SELF_021249F4
#include "psz_ov017.h"

void StoryCmd_StartQuake(void *vm)
{
    unsigned int quake_power = StoryScript_PopInt(vm);
    void *mgr = StoryEventMgr_GetInstance();

    StoryEventMgr_StartQuake(mgr, quake_power);
}
