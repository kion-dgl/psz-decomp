// FUN_overlay_17__0212489c - readable. matched: src/ov017/FUN_overlay_17__0212489c.c
/* Script command SetEventPicture(pic_id): immediately display an event picture CG. */
#define OV_SELF_0212489C
#include "psz_ov017.h"

void StoryCmd_SetEventPicture(void *vm)
{
    unsigned int pic_id = StoryScript_PopInt(vm);
    void *mgr = StoryEventMgr_GetInstance();

    StoryEventMgr_SetEventPicture(mgr, pic_id, 0);
}
