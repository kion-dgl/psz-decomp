// FUN_overlay_12__021291cc - readable. matched: src/ov012/FUN_overlay_12__021291cc.c
/* Destroy the Storage resource block and free its memory. */
#define OV_SELF_021291CC
#include "psz_ov012_b.h"

int *CityFacB_StorageRes_Delete(int *ctx) {
    void *pkt;
    ctx[0]=OV012B_SYM_U32(g_CityFacB_StorageResVtbl);
    pkt=Gp2_MsgMgrGetInstance();
    if(pkt && ctx[1]>=0) {
        MsgMgr_UnloadBank(pkt,ctx[1]);
        ctx[1]=-1;
    }
    CityFacB_StorageRes_ReleasePrimaryGfx(ctx);
    CityFacB_StorageRes_ReleaseExtraGfx(ctx);
    psz_delete(ctx);
    return ctx;
}
