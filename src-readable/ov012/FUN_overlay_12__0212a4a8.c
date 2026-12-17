// FUN_overlay_12__0212a4a8 - readable. matched: src/ov012/FUN_overlay_12__0212a4a8.c
/* Initialize the trade inventory backup record with empty slot sentinels. */
#define OV_SELF_0212A4A8
#include "psz_ov012_b.h"

void *CityFacB_TradeBackup_Ctor(int *ctx) {
    int i;
    ctx[0]=0;
    FbMem_ZeroBytes(ctx+1,32);
    ctx[9]=0;
    ctx[10]=0;
    ctx[11]=0;
    for(i=0;i<8;i++)ctx[i+1]=-1;
    return ctx;
}
