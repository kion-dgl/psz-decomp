// FUN_overlay_15__0211f4f8 - readable. matched: src/ov015/FUN_overlay_15__0211f4f8.c
/* Fill an array of 8-byte entries with a 6-byte MAC prefix. */
#define OV_SELF_0211F4F8
#define OV015A_V_WIFIPLAYA_MEMCPY_1
#include "psz_ov015_a.h"

void WifiPlayA_AossFillMacPrefixTable(int count,unsigned char *out,const void *prefix) {
    int i;
    for(i=0;i<count;i++,out+=8) {
        WifiPlayA_MemCpy(out,prefix,6);
        OV_U16_AT(out, 6)=WifiPlayA_AossNextRandom();
        OV_U16_AT(out, 6)=WifiPlayA_Htons(OV_U16_AT(out, 6));
    }
}
