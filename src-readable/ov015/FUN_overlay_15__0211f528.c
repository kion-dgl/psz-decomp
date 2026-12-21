// FUN_overlay_15__0211f528 - readable. matched: src/ov015/FUN_overlay_15__0211f528.c
/* Update the AOSS progress state and invoke the status callback on change. */
#define OV_SELF_0211F528
#include "psz_ov015_a.h"

int WifiPlayA_AossNotifyState(int state){
    if(state==-1){
        g_WifiPlayA_AossSessionVars[1]=state;
        return 0;
    }
    if(g_WifiPlayA_AossSessionVars[1]!=state){
        g_WifiPlayA_AossSessionVars[1]=state;
        return WifiPlayA_WcmNotifyEvent(state);
    }
    return 0;
}
