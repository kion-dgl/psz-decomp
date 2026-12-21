// FUN_overlay_6__02120170 - readable. matched: src/ov006/FUN_overlay_6__02120170.c
/* Start the embedded staff credits roll and configure its scroll speed. */
#define OV_SELF_02120170
#include "psz_ov006.h"

void EndingCredits_StartRoll(char *ctrl, unsigned int scroll_speed)
{
    EndingCredits_RollStart(ctrl + 920);
    EndingCredits_RollSetSpeed(ctrl + 920, scroll_speed);
}
