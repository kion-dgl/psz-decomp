// FUN_overlay_15__02130b6c - readable. matched: src/ov015/FUN_overlay_15__02130b6c.c
/* Load transfer-scan UI, display DS owner nickname, and start AP beacon scan. */
#define OV_SELF_02130B6C
#include "psz_ov015_b.h"

void WifiPlayB_EnterTransferScanScene(void)
{
    unsigned short buf[54];

    g_WifiPlayB_TransferScanState = 0;
    WifiPlayB_LoadTransferScanBg();
    WifiPlayB_SetTopTitleId(8);
    WifiPlayB_SetFooterGuide(2);
    OS_GetOwnerInfo(&buf[11]);
    AT1_MI_CpuFill16(0, buf, 0x16);
    AT1_MI_CpuCopy16(&buf[13], buf, buf[24] * 2);
    WifiPlayB_DrawLabeledStatusMsg(buf, 0x28);
    WifiPlayB_ResetMenuChoice(0);
    WifiPlayB_StartApScan(WifiPlayB_TransferScanCallback);
    WifiPlayB_PlaySfx(11);
    WifiPlayB_SetNextSceneProc(WifiPlayB_TransferScanLoopProc);
}
