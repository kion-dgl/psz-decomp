// FUN_overlay_15__0211f984 - readable. matched: src/ov015/FUN_overlay_15__0211f984.c
/* Compare two 16-bit sequence numbers for monotonic progression. */
#define OV_SELF_0211F984
#define OV015A_V_WIFIPLAYA_AOSSSCRAMBLEBUFFER_1
#define OV015A_V_WIFIPLAYA_MEMCMP_1
#define OV015A_V_WIFIPLAYA_NTOHS_1
#define OV015A_V_WIFIPLAYA_STRLEN_3
#include "psz_ov015_a.h"

int WifiPlayA_AossCheckSeqDelta(unsigned short *previous,unsigned short *next) {
    int status_code=0,a,b;
    WifiPlayA_AossScrambleBuffer(next,8,OV_VPTR(g_WifiPlayA_AossScrambleKey),WifiPlayA_StrLen(OV_VPTR(g_WifiPlayA_AossScrambleKey)));
    if(WifiPlayA_MemCmp(previous,next,6))status_code--;
    else {
        a=WifiPlayA_Ntohs(previous[3]);
        b=WifiPlayA_Ntohs(next[3]);
        if(a+1!=b)status_code-=2;
    }
    return status_code;
}
