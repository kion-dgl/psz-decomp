// FUN_overlay_15__02128000 - readable. matched: src/ov015/FUN_overlay_15__02128000.c
/* Spawn the background task polling WFC connection test completion. */
#define OV_SELF_02128000
#define OV015A_V_WIFIPLAYB_TASKCREATE_4
#include "psz_ov015_a.h"

void *WifiPlayA_ConnTestStartPoll(void){return WifiPlayB_TaskCreate(0,((unsigned int)WifiPlayA_ConnTestPollTask),0,120);}
