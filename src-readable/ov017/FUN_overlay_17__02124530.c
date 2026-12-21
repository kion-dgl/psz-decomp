// FUN_overlay_17__02124530 - readable. matched: src/ov017/FUN_overlay_17__02124530.c
/* Script command WriteSaveWork(): trigger a save write and push its start status. */
#define OV_SELF_02124530
#include "psz_ov017.h"

void StoryCmd_WriteSaveWork(void *vm)
{
    int status = StoryEventMgr_WriteSaveWork(StoryEventMgr_GetInstance());

    StoryScript_PushInt(vm, status);
}
