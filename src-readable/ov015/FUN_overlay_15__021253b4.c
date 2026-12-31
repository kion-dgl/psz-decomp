// FUN_overlay_15__021253b4 - readable. matched: src/ov015/FUN_overlay_15__021253b4.c
/* Draw a localized message together with an accompanying header label. */
#define OV_SELF_021253B4
#define OV015A_V_WIFIPLAYA_ISTOUCHINBACKBUTTON_1
#define OV015A_V_WIFIPLAYA_MSGTABLEGETSTRING_1
#define OV015A_V_WIFIPLAYA_SCENEGETCURRENT_1
#define OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_4
#define OV015A_V_WIFIPLAYB_CANVASGETSHARED_2
#include "psz_ov015_a.h"

void WifiPlayA_DrawLabeledMessage(const char *label, unsigned message) {
    void *renderer = WifiPlayB_CanvasGetShared(0, 0);
    void *text = WifiPlayA_MsgTableGetString(g_WifiPlayA_MsgArchive, message);
    unsigned style = WifiPlayA_IsTouchInBackButton();
    unsigned x, y;
    WifiPlayB_CanvasDrawWrapped(renderer, 13, 60, 230, 94, 2, style, text);
    x = WifiPlayA_SceneGetCurrent();
    y = WifiPlayA_SceneGetCurrent();
    WifiPlayB_CanvasDrawString(renderer, g_WifiPlayA_LabeledMsgCoords[x].x, g_WifiPlayA_LabeledMsgCoords[y].y, 2, 521, label);
    WifiPlayB_CanvasFlush(renderer);
}
