// FUN_overlay_15__021212c0 - readable. matched: src/ov015/FUN_overlay_15__021212c0.c
/* Stop an active WCM AP scan and return to idle state. */
#define OV_SELF_021212C0
#define OV015A_V_AT1_OS_DISABLEINTERRUPTS_1
#define OV015A_V_WCM_SEARCHINDEXED_2
#include "psz_ov015_a.h"

int WifiPlayA_WcmStopSearch(void){
    int irq=AT1_OS_DisableInterrupts();
    if(g_WifiPlayA_WcmDriverState[6]==5&&WCM_SearchIndexed(0,0,0)==3){
        g_WifiPlayA_WcmDriverState[6]=4;
        AT1_OS_RestoreInterrupts(irq);
        return 1;
    }
    AT1_OS_RestoreInterrupts(irq);
    return 0;
}
