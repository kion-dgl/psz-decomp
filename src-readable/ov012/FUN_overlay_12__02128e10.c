// FUN_overlay_12__02128e10 - readable. matched: src/ov012/FUN_overlay_12__02128e10.c
/* Lazily load the Storage facility message bank. */
#define OV_SELF_02128E10
#include "psz_ov012_b.h"

void CityFacB_StorageRes_LoadMsgBank(int *ctx) {
    if(ctx[1]==-1) {
        void *manager=Gp2_MsgMgrGetInstance();
        if(manager)ctx[1]=MsgMgr_LoadBank(manager,g_CityFacB_StorageMsgBankPath,11);
    }
}
