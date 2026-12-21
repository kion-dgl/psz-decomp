// FUN_overlay_15__02128014 - readable. matched: src/ov015/FUN_overlay_15__02128014.c
/* Poll WFC connection test status and mark completion when done. */
#define OV_SELF_02128014
#define OV015A_V_G_WIFIPLAYA_CONNTESTSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_ConnTestPollTask(void *task,unsigned unused_data) {if(WifiPlayB_ConnTestStep()){(g_WifiPlayA_ConnTestState)[123553]=1;WifiPlayB_TaskDestroySelf(0,task);}}
