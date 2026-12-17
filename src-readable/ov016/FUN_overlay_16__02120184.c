// FUN_overlay_16__02120184 - readable. matched: src/ov016/FUN_overlay_16__02120184.c
/* Clear and destroy the credits text box canvas and unload the credits message bank. */
#define OV_SELF_02120184
#include "psz_ov016.h"

void MovieCredits_Shutdown(char *credits)
{
    void *text_box = OV_VPTR_AT(credits, 4);
    void *msg_mgr;
    if (text_box) {
        TextBoxCanvas_ClearSurface(text_box, 0);
        text_box = OV_VPTR_AT(credits, 4);
        if (text_box) {
            if (text_box)
                OV16_VCALL_SLOT1_RET(text_box);
            OV_VPTR_AT(credits, 4) = 0;
        }
    }
    msg_mgr = Gp2_MsgMgrGetInstance();
    if (msg_mgr)
        MsgMgr_UnloadBank(msg_mgr, OV_S32_AT(credits, 28));
}
