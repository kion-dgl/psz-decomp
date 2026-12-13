// FUN_overlay_15__0212536c - readable. matched: src/ov015/FUN_overlay_15__0212536c.c
/* Look up and draw a localized message string on the top canvas. */
#define OV_SELF_0212536C
#define OV015A_V_WIFIPLAYA_ISTOUCHINBACKBUTTON_1
#define OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_3
#define OV015A_V_WIFIPLAYB_CANVASGETSHARED_1
#include "psz_ov015_a.h"

void WifiPlayA_DrawMessageById(unsigned message){
    void *renderer=WifiPlayB_CanvasGetShared(0,0);
    void *text=WifiPlayA_MsgTableGetString(g_WifiPlayA_MsgArchive,message);
    unsigned style=WifiPlayA_IsTouchInBackButton();
    WifiPlayB_CanvasDrawWrapped(renderer,13,40,230,112,2,style,text);
    WifiPlayB_CanvasFlush(renderer);
}
