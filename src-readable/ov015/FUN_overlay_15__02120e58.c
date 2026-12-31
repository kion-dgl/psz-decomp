// FUN_overlay_15__02120e58 - readable. matched: src/ov015/FUN_overlay_15__02120e58.c
/* Forward a wireless state event to the registered AOSS callback. */
#define OV_SELF_02120E58
#define OV015A_V_G_WIFIPLAYA_AOSSCALLBACKS_3
#include "psz_ov015_a.h"

int WifiPlayA_WcmNotifyEvent(unsigned state)
{
    void (*callback)(unsigned)=g_WifiPlayA_AossCallbacks[1];
    if(callback)callback(state);
    return 0;
}
