// FUN_overlay_17__02121208 - readable. matched: src/ov017/FUN_overlay_17__02121208.c
/* Stop the currently playing story event BGM with immediate fade-out. */
#define OV_SELF_02121208
#include "psz_ov017.h"

void StoryEventMgr_StopBgm(void)
{
    SoundMgr_StopBgm(0);
}
