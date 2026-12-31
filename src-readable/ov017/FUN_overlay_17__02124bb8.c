// FUN_overlay_17__02124bb8 - readable. matched: src/ov017/FUN_overlay_17__02124bb8.c
/* Script command StopLoopSe(): clear the active looping sound effect flag. */
#define OV_SELF_02124BB8
#include "psz_ov017.h"

void StoryCmd_StopLoopSe(void)
{
    StoryEventMgr_StopLoopSe(StoryEventMgr_GetInstance());
}
