// FUN_overlay_15__02121b74 - readable. matched: src/ov015/FUN_overlay_15__02121b74.c
/* Free memory under the WFC utility mutex using the heap callback. */
#define OV_SELF_02121B74
#include "psz_ov015_a.h"

void WifiPlayA_WfcMutexFree(int name,void *ptr,int size){
    if(ptr&&size>0){
        OS_LockMutex(OV_VPTR(g_WifiPlayA_WfcAllocMutex));
        OV015A_CALL_VFREE(g_WifiPlayA_WfcAllocHooks[3], ptr);
        OS_UnlockMutex(OV_VPTR(g_WifiPlayA_WfcAllocMutex));
    }
}
