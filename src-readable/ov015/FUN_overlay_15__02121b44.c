// FUN_overlay_15__02121b44 - readable. matched: src/ov015/FUN_overlay_15__02121b44.c
/* Allocate memory under the WFC utility mutex using the heap callback. */
#define OV_SELF_02121B44
#include "psz_ov015_a.h"

void *WifiPlayA_WfcMutexAlloc(int name,int size){
    if(size>0){
        void *ptr;
        OS_LockMutex(OV_VPTR(g_WifiPlayA_WfcAllocMutex));
        ptr=((void *(*)(int))g_WifiPlayA_WfcAllocHooks[1])(size);
        OS_UnlockMutex(OV_VPTR(g_WifiPlayA_WfcAllocMutex));
        return ptr;
    }
    return 0;
}
