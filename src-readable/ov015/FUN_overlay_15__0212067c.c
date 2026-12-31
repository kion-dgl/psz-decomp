// FUN_overlay_15__0212067c - readable. matched: src/ov015/FUN_overlay_15__0212067c.c
/* Shut down the SOC network stack and disconnect wireless WCM. */
#define OV_SELF_0212067C
#include "psz_ov015_a.h"

int WifiPlayA_AossCleanupNetwork(void) {if(SOC_Cleanup()<0)return -1;return -(WifiPlayA_WcmDisconnectSync()!=0);}
