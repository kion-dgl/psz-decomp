// FUN_overlay_17__0211ff64 - readable. matched: src/ov017/FUN_overlay_17__0211ff64.c
/* Queue a deferred event picture CG transition to pic_id and return the controller pointer. */
#define OV_SELF_0211FF64
#include "psz_ov017.h"

void *StoryBg_QueueEventPicture(unsigned int *bg_ctrl, unsigned int pic_id)
{
    bg_ctrl[2] = 1;
    bg_ctrl[3] = pic_id;
    bg_ctrl[4] = 1;
    return bg_ctrl;
}
