// FUN_overlay_17__021249a4 - readable. matched: src/ov017/FUN_overlay_17__021249a4.c
/* Script command StartFilter(idx, r, g, b, a): pack RGBA channels and enable the screen color filter. */
#define OV_SELF_021249A4
#include "psz_ov017.h"

void StoryCmd_StartFilter(void *vm)
{
    unsigned int alpha = StoryScript_PopInt(vm);
    unsigned int blue = StoryScript_PopInt(vm);
    unsigned int green = StoryScript_PopInt(vm);
    unsigned int red = StoryScript_PopInt(vm);
    unsigned int filter_idx = StoryScript_PopInt(vm);

    StoryEventMgr_StartFilter(StoryEventMgr_GetInstance(), filter_idx, (alpha << 24) + (red << 16) + (green << 8) + blue);
}
