// FUN_overlay_17__02124b74 - readable. matched: src/ov017/FUN_overlay_17__02124b74.c
/* Script command StopBGM(): stop the currently playing story event BGM. */
#define OV_SELF_02124B74
#include "psz_ov017.h"

void StoryCmd_StopBGM(void)
{
    StoryEventMgr_GetInstance();
    StoryEventMgr_StopBgm();
}
