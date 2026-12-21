// FUN_overlay_12__02127a90 - readable. matched: src/ov012/FUN_overlay_12__02127a90.c
/* Lazily load the Custom Shop message bank into the resource block. */
#define OV_SELF_02127A90
#include "psz_ov012_b.h"

void CityFacB_CustomMenu_LoadMsgBank(int *ctx) {
    if(ctx[1]==-1) {
        void *manager=Gp2_MsgMgrGetInstance();
        if(manager)ctx[1]=MsgMgr_LoadBank(manager,g_CityFacB_CustomMsgBankPath,11);
    }
}
