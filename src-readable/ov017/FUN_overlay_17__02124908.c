// FUN_overlay_17__02124908 - readable. matched: src/ov017/FUN_overlay_17__02124908.c
/* Script command DeleteEventPicture(): remove the active event picture CG sprite. */
#define OV_SELF_02124908
#include "psz_ov017.h"

void StoryCmd_DeleteEventPicture(void)
{
    StoryEventMgr_DeleteEventPicture(StoryEventMgr_GetInstance());
}
