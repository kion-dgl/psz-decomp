// FUN_overlay_6__0211f30c - readable. matched: src/ov006/FUN_overlay_6__0211f30c.c
/* Construct the ending-sequence controller, its script parser, credits roll, and 15 BG records. */
#define OV_SELF_0211F30C
#include "psz_ov006.h"

void *EndingCredits_Ctor(char *ctrl)
{
    char *bg_rec;
    char *bg_end;

    OV_PTR_AT(EndingCreditsPair, ctrl, 0) = g_EndingCredits_InitHandler;
    OV_S32_AT(ctrl, 8) = 0;
    ctrl[12] = 0;
    OV_S32_AT(ctrl, 16) = 0;
    OV_S32_AT(ctrl, 20) = 0;
    OV_S32_AT(ctrl, 24) = 0;
    OV_S32_AT(ctrl, 28) = 0;
    OV_S32_AT(ctrl, 32) = 0;
    OV_S32_AT(ctrl, 36) = 0;
    OV_S32_AT(ctrl, 40) = 0;
    OV_S32_AT(ctrl, 44) = 0;
    OV_S32_AT(ctrl, 48) = 0;
    OV_S32_AT(ctrl, 52) = 0;
    OV_S32_AT(ctrl, 56) = 0;
    OV_S32_AT(ctrl, 60) = 0;
    OV_S32_AT(ctrl, 64) = 0;
    OV_S32_AT(ctrl, 68) = -1;
    EndingCredits_ScriptCtor(ctrl + 72);
    OV_S32_AT(ctrl, 748) = 0;
    OV_S32_AT(ctrl, 752) = 0;
    OV_S32_AT(ctrl, 756) = 0;
    OV_S32_AT(ctrl, 760) = 0;
    OV_S32_AT(ctrl, 764) = 0;
    OV_S32_AT(ctrl, 768) = 0;
    PSZ_Str16_Init(ctrl + 772);
    PSZ_Str16_Init(ctrl + 788);
    OV_S32_AT(ctrl, 872) = 0;
    OV_S32_AT(ctrl, 876) = 0;
    OV_S32_AT(ctrl, 880) = 0;
    OV_S32_AT(ctrl, 884) = 0;
    EndingCredits_RollCtor(ctrl + 920);
    bg_rec = ctrl + 3532;
    bg_end = ctrl + 4372;
    do {
        ScreenFade_ClearBlock(bg_rec);
        bg_rec += OV006_BG_REC_STRIDE;
    } while (bg_rec < bg_end);
    OV_S32_AT(ctrl, 4372) = 0;
    OV_S32_AT(ctrl, 4376) = 0;
    OV_U16_AT(ctrl, 4380) = 65535;
    OV_U16_AT(ctrl, 4382) = 65535;
    OV_S32_AT(ctrl, 4384) = 0;
    OV_S32_AT(ctrl, 4388) = 0;
    OV_S32_AT(ctrl, 4392) = 0;
    OV_U16_AT(ctrl, 4396) = 65535;
    OV_U16_AT(ctrl, 4398) = 65535;
    OV_S32_AT(ctrl, 4400) = 0;
    return ctrl;
}
