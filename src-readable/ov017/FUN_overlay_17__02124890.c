// FUN_overlay_17__02124890 - readable. matched: src/ov017/FUN_overlay_17__02124890.c
/* Script command DeleteBackground(): remove the active story background sprite. */
#define OV_SELF_02124890
#include "psz_ov017.h"

void StoryCmd_DeleteBackground(void)
{
    StoryEventMgr_DeleteBackground(StoryEventMgr_GetInstance());
}
