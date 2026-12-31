// FUN_overlay_15__02130248 - readable. matched: src/ov015/FUN_overlay_15__02130248.c
/* Initialize WCM with active profile slot and schedule connection poll task. */
#define OV_SELF_02130248
#include "psz_ov015_b.h"

void WifiPlayB_StartWcmConnTest(void){
    WifiPlayB_02130248_Config config;
    unsigned mode;
    unsigned char *state=WifiPlayB_GetActiveProfile();
    AT1_MI_CpuCopy32(OV015B_SYM_VPTR(g_WifiPlayB_WcmInitTemplate),&config,12);
    WifiPlayB_GetUtilityMode(0,&mode);
    if(mode==2)config.p[2]=4;else config.p[2]=OV_U8((state[244]+1));
    if(!Upper6_Wcm_InitAndStart(&config))OS_Terminate();
    if(mode==0)DwcAc_CopyApConfigSlot(state[244],state);
    WifiPlayB_SpawnTask(0,WifiPlayB_ConnTestPollTask,0,120);
}
