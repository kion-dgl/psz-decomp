// FUN_overlay_16__021200f8 - readable. matched: src/ov016/FUN_overlay_16__021200f8.c
/* Allocate and configure the credits text box canvas, load the credits message bank, and reset the script. */
#define OV_SELF_021200F8
#include "psz_ov016.h"

int MovieCredits_Init(char *credits)
{
    void *text_box;
    void *msg_mgr;
    MovieTextBoxConfig box_cfg;
    OV_U32_AT(credits, 0) = 0;
    OV_U32_AT(credits, 20) = 0;
    OV_U32_AT(credits, 24) = 0;
    OV_U32_AT(credits, 12) = 0;
    OV_U32_AT(credits, 16) = 0;
    OV_U32_AT(credits, 28) = 0;
    OV_U32_AT(credits, 8) = 0;
    text_box = psz_new(60);
    if (text_box)
        text_box = PaletteFade_Ctor(text_box);
    OV_VPTR_AT(credits, 4) = text_box;
    if (!text_box)
        return 0;
    PaletteFade_UploadBlackPltt(text_box, 1);
    box_cfg = *OV_PTR(MovieTextBoxConfig *, OV_U32(g_MovieCredits_TextBoxCfg));
    TextCanvas_InitFromDesc(OV_VPTR_AT(credits, 4), &box_cfg);
    TextBoxCanvas_ClearSurface(OV_VPTR_AT(credits, 4), 0);
    msg_mgr = Gp2_MsgMgrGetInstance();
    if (msg_mgr) {
        int bank_id = MsgMgr_LoadBank(msg_mgr, *OV_PTR(unsigned int *, OV_U32(g_MovieCredits_MsgBankPath)), 10);
        OV_S32_AT(credits, 28) = bank_id;
        if (bank_id == -1)
            return 0;
    }
    MovieCreditsScript_Reset(credits + 32);
    OV_U32_AT(credits, 44) = OV_U32_AT(credits, 28);
    return 1;
}
