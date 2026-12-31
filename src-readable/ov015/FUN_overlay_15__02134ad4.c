// FUN_overlay_15__02134ad4 - readable. matched: src/ov015/FUN_overlay_15__02134ad4.c
/* Drive the top-level download-play and data-sharing transfer state machine. */
#define OV_SELF_02134AD4
#include "psz_ov015_b.h"

void WifiPlayB_SessionUpdateTick(void) {
    unsigned int prior, tick;
    switch(g_WifiPlayB_SessionCtx[0xa90]) {
    case 1:
        if(g_WifiPlayB_SessionCtx[0xaac]==1) {
            g_WifiPlayB_SessionCtx[0xaac]=0;
            WifiPlayB_SessionStart();
        } else if(g_WifiPlayB_SessionCtx[0xaac]==2) {
            g_WifiPlayB_SessionCtx[0xaac]=0;
            g_WifiPlayB_SessionCtx[0xa90]=34;
        }
        break;
    case 2: WifiPlayB_SessionStepChannelScan(); break;
    case 3: WifiPlayB_SessionInitMbParent(); g_WifiPlayB_SessionCtx[0xa90]=4; break;
    case 4: ++*OV_U32PTR((g_WifiPlayB_SessionCtx+ 2712)); WifiPlayB_SessionStepMultiboot(); break;
    case 5: case 6: WifiPlayB_SessionStepMultiboot(); break;
    case 7: WifiPlayB_SessionBeginDataLink(); break;
    case 8: case 9: case 10: WifiPlayB_SessionStepDataLink(); break;
    case 11: WifiPlayB_SessionMarkTransferDone(); break;
    case 16: *OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716))=0; g_WifiPlayB_SessionCtx[0xa90]=17; break;
    case 17:
        prior=(*OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716)))++;
        if(prior>30) WifiPlayB_SessionFinishShutdown();
        break;
    case 18:
        MBi_EndWirelessLocked();
        *OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716))=0;
        g_WifiPlayB_SessionCtx[0xa90]=22;
        break;
    case 19:
        prior=(*OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716)))++;
        if(prior>30 && WifiPlayB_WmGetState()==1) {
            WifiPlayB_WmPowerOffAsync(); g_WifiPlayB_SessionCtx[0xa90]=20;
        }
        break;
    case 21:
        WifiPlayB_WmShutdownSession();
        *OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716))=0;
        g_WifiPlayB_SessionCtx[0xa90]=22;
        break;
    case 22:
        prior=(*OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716)))++;
        if(prior>30 && WifiPlayB_WmGetState()==1) {
            WifiPlayB_WmPowerOffAsync(); g_WifiPlayB_SessionCtx[0xa90]=23;
        }
        break;
    case 24:
        WifiPlayB_WmShutdownSession();
        *OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716))=0;
        g_WifiPlayB_SessionCtx[0xa90]=25;
        break;
    case 25:
        prior=(*OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716)))++;
        if(prior>30 && WifiPlayB_WmGetState()==1) {
            WifiPlayB_WmPowerOffAsync(); g_WifiPlayB_SessionCtx[0xa90]=26;
        }
        break;
    case 27:
        WifiPlayB_WmShutdownSession();
        *OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716))=0;
        g_WifiPlayB_SessionCtx[0xa90]=28;
        break;
    case 28:
        prior=(*OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716)))++;
        if(prior>30) {
            if(WifiPlayB_WmGetState()==1) {
                WifiPlayB_WmPowerOffAsync(); g_WifiPlayB_SessionCtx[0xa90]=29;
            } else {
                tick=*OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716));
                if(tick%30==1 && tick>55) WifiPlayB_WmShutdownSession();
            }
        }
        break;
    case 32:
        WifiPlayB_WmShutdownSession();
        *OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716))=0;
        g_WifiPlayB_SessionCtx[0xa90]=33;
        break;
    case 33:
        prior=(*OV_U32PTR((g_WifiPlayB_SessionCtx+ 2716)))++;
        if(prior>30 && WifiPlayB_WmGetState()==1) {
            WifiPlayB_WmPowerOffAsync(); g_WifiPlayB_SessionCtx[0xa90]=34;
        }
        break;
    case 30: WifiPlayB_WmShutdownSession(); break;
    case 34: break;
    }
}
