// FUN_overlay_15__0212118c - readable. matched: src/ov015/FUN_overlay_15__0212118c.c
/* Lock and copy up to capacity AP entries from the WCM AP list. */
#define OV_SELF_0212118C
#include "psz_ov015_a.h"

int WifiPlayA_WcmSnapshotApList(unsigned char *out,int capacity) {
    int n,i;
    WCM_LockApList(1);
    n=WCM_CountApList();
    if(n>0) {
        for(i=0;i<n;i++) {
            if(i>=capacity)break;
            AT1_MI_CpuCopy32(WCM_PointApList((unsigned short)i),out,192);
            out+=192;
        }
    }
    WCM_LockApList(0);
    return n;
}
