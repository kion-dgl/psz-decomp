// FUN_overlay_15__0211f180 - readable. matched: src/ov015/FUN_overlay_15__0211f180.c
/* Free dynamically allocated AOSS session receive and work buffers. */
#define OV_SELF_0211F180
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_2
#include "psz_ov015_a.h"

void WifiPlayA_AossFreeBuffers(void){
    if(g_WifiPlayA_AossContext[3]){
        WifiPlayA_AossFree(g_WifiPlayA_AossContext[3]);
        g_WifiPlayA_AossContext[3]=0;
    }
    if(g_WifiPlayA_AossContext[1]){
        WifiPlayA_AossFree(g_WifiPlayA_AossContext[1]);
        g_WifiPlayA_AossContext[1]=0;
    }
}
