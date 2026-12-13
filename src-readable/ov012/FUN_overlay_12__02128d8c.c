// FUN_overlay_12__02128d8c - readable. matched: src/ov012/FUN_overlay_12__02128d8c.c
/* Unload the Storage message bank and release all G2D resource handles. */
#define OV_SELF_02128D8C
#include "psz_ov012_b.h"

int *CityFacB_StorageRes_Dtor(int *ctx) {
    void *pkt;
    ctx[0]=OV012B_SYM_U32(g_CityFacB_StorageResVtbl);
    pkt=Gp2_MsgMgrGetInstance();
    if(pkt && ctx[1]>=0) {
        MsgMgr_UnloadBank(pkt,ctx[1]);
        ctx[1]=-1;
    }
    CityFacB_StorageRes_ReleasePrimaryGfx(ctx);
    CityFacB_StorageRes_ReleaseExtraGfx(ctx);
    return ctx;
}
