// FUN_overlay_15__02133614 - readable. matched: src/ov015/FUN_overlay_15__02133614.c
/* Set MB state to sending, start MB_CommStartSending, and register segment. */
#define OV_SELF_02133614
#include "psz_ov015_b.h"

void WifiPlayB_MbStartSendAndRegister(void *config,unsigned mode){
    WifiPlayB_MbSetState(2);
    if(MB_CommStartSending(mode)){WifiPlayB_MbSetState(7);return;}
    if(!WifiPlayB_MbLoadAndRegisterFile(config))OS_Terminate();
}
