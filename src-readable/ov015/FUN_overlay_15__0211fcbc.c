// FUN_overlay_15__0211fcbc - readable. matched: src/ov015/FUN_overlay_15__0211fcbc.c
/* Copy a length-prefixed sub-record from an AOSS TLV buffer. */
#define OV_SELF_0211FCBC
#define OV015A_V_WIFIPLAYA_MEMCPY_1
#include "psz_ov015_a.h"

int WifiPlayA_AossReadSubRecord(const unsigned char *p,void *out) {
    const unsigned char *h=p+6;
    int n=WifiPlayA_Ntohs(OV015A_CU16_AT(h, 2));
    if(n<=0)return -1;
    if(*h!=112)return -1;
    WifiPlayA_MemCpy(out,h+6,n);
    return 0;
}
