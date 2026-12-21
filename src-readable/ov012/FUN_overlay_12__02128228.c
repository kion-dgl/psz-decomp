// FUN_overlay_12__02128228 - readable. matched: src/ov012/FUN_overlay_12__02128228.c
/* Look up a localized string by index from a resource block message bank. */
#define OV_SELF_02128228
#include "psz_ov012_b.h"

void *CityFacB_ResBlock_LookupMsg(int *ctx, int index) {
    if(ctx[1]>=0) {
        void *pkt=Gp2_MsgMgrGetInstance();
        if(!pkt)return 0;
        if(index>=0)return ResourceTable_LookupEntry(pkt,ctx[1],0,index);
        return 0;
    }
    return 0;
}
