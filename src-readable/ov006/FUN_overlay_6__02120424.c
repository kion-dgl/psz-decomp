// FUN_overlay_6__02120424 - readable. matched: src/ov006/FUN_overlay_6__02120424.c
/* Destroy the ending controller's credits roll and script parser, then return the controller. */
#define OV_SELF_02120424
#include "psz_ov006.h"

void *EndingCredits_Dtor(unsigned char *ctrl)
{
    EndingCredits_RollDtor(ctrl + 920);
    EndingCredits_ScriptDtor(ctrl + 72);
    return ctrl;
}
