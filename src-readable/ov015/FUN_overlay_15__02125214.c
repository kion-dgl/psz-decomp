// FUN_overlay_15__02125214 - readable. matched: src/ov015/FUN_overlay_15__02125214.c
/* Load dialog assets and render a modal message box. */
#define OV_SELF_02125214
#define OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_2
#include "psz_ov015_a.h"

int WifiPlayA_DialogOpen(int a, int b, int c) {
    void *obj;
    int status_val;

    if (g_WifiPlayA_DialogState) {
        return 0;
    }
    WifiPlayA_LoadAssetWithCallback(OV_VPTR(((unsigned int)g_WifiPlayA_DialogAssetPath)), OV_VPTR(((unsigned int)GXS_LoadBG0Scr)));
    OV015A_REG_BG0OFS_SUB_S32 = 0x01920000;
    obj = WifiPlayB_CanvasGetShared(1, 0);
    status_val = WifiPlayA_MsgTablePatchDigit(g_WifiPlayA_MsgArchive, a, b, c);
    WifiPlayB_CanvasDrawWrapped(obj, 0x14, 0, 0xd8, 0x40, 2, WifiPlayA_IsTouchInBackButton(), status_val);
    WifiPlayB_CanvasFlush(obj);
    g_WifiPlayA_DialogState = 1;
    return 1;
}
