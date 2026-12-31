// FUN_overlay_15__02130bd8 - readable. matched: src/ov015/FUN_overlay_15__02130bd8.c
/* Load transfer-scan BG graphics and configure main/sub BG priorities. */
#define OV_SELF_02130BD8
#include "psz_ov015_b.h"

unsigned int WifiPlayB_LoadTransferScanBg(void) {
    OvVu16 *sub=OV015B_REG_SUB_BG0CNT_PTR, *main=OV015B_REG_MAIN_BG0CNT_PTR;
    unsigned int value;
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_TransferBgCharPath), OV_PTR(WifiPlayB_02130BD8_Copy, OV_U32(GX_LoadBG2Char)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_TransferBgPalPath), OV_PTR(WifiPlayB_02130BD8_Copy, OV_U32(GX_LoadBGPltt)));
    WifiPlayB_LoadBgAsset(OV015B_SYM_VPTR(g_WifiPlayB_TransferBgScrPath), OV_PTR(WifiPlayB_02130BD8_Copy, OV_U32(GX_LoadBG2Scr)));
    sub[0]=(sub[0]&~3)|3;
    sub[1]=(sub[1]&~3)|3;
    main[0]=(main[0]&~3)|3;
    main[1]=(main[1]&~3)|3;
    value=(main[2]&~3)|3;
    main[2]=value;
    return value;
}
