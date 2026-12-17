// FUN_overlay_15__021205cc - readable. matched: src/ov015/FUN_overlay_15__021205cc.c
/* Swap the lower and upper halves of a buffer using temporary storage. */
#define OV_SELF_021205CC
#define OV015A_V_WIFIPLAYA_MEMCPY_1
#include "psz_ov015_a.h"

void WifiPlayA_AossSwapHalves(char *p,int n,char *scratch_buf) {int half=n/2;WifiPlayA_MemCpy(scratch_buf,p+half,half);WifiPlayA_MemCpy(scratch_buf+half,p,half);WifiPlayA_MemCpy(p,scratch_buf,n);}
