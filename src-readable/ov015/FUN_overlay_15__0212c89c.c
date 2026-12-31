// FUN_overlay_15__0212c89c - readable. matched: src/ov015/FUN_overlay_15__0212c89c.c
/* Format the WFC error code and draw the corresponding error message. */
#define OV_SELF_0212C89C
#define OV015A_V_G_WIFIPLAYA_MSGARCHIVE_1
#define OV015A_V_WIFIPLAYA_MSGTABLEGETSTRING_2
#define OV015A_V_WIFIPLAYA_SCENEGETCURRENT_3
#include "psz_ov015_a.h"

void WifiPlayA_ErrorScreenDraw(void)
{
    unsigned short wbuf[8];
    int kind;
    char buf[8];
    int err, msg_id, y, x;
    void *canvas, *msg;
    WifiPlayA_SceneGetSubModes(0, &kind);
    err = g_WifiPlayA_ErrorScreenState;
    if (err >= -20099) msg_id = 0;
    else if (err >= -20100) msg_id = 2;
    else if (err >= -20101) msg_id = 19;
    else if (err >= -20107) msg_id = 2;
    else if (err >= -20108) msg_id = 18;
    else if (err >= -20109) msg_id = 2;
    else if (err >= -20110) msg_id = 3;
    else if (err >= -20999) msg_id = 2;
    else if (err >= -22999) msg_id = 0;
    else if (err >= -23999) msg_id = 19;
    else if (err >= -49999) msg_id = 0;
    else if (err >= -50002) msg_id = 7;
    else if (err >= -50003) msg_id = 5;
    else if (err >= -50098) msg_id = 0;
    else if (err >= -50099) msg_id = (kind == 2) ? 5 : 7;
    else if (err >= -51098) msg_id = 0;
    else if (err >= -51099) msg_id = (kind == 2) ? 5 : 8;
    else if (err >= -51102) msg_id = 9;
    else if (err >= -51103) msg_id = 5;
    else if (err >= -51199) msg_id = 0;
    else if (err >= -51299) msg_id = 20;
    else if (err >= -51302) msg_id = 21;
    else if (err >= -51303) msg_id = 4;
    else if (err >= -51999) msg_id = 0;
    else if (err >= -52002) msg_id = 10;
    else if (err >= -52003) msg_id = 22;
    else if (err >= -52099) msg_id = 0;
    else if (err >= -52103) msg_id = 11;
    else if (err >= -52199) msg_id = 0;
    else if (err >= -52203) msg_id = 11;
    else if (err >= -52299) msg_id = 0;
    else if (err >= -52399) msg_id = 2;
    else if (err >= -52999) msg_id = 0;
    else if (err >= -53299) msg_id = 2;
    else msg_id = 0;
    canvas = WifiPlayB_CanvasGetShared(0, g_WifiPlayA_ErrorMsgTable[WifiPlayA_SceneGetCurrent()]);
    msg = WifiPlayA_MsgTableGetString(g_WifiPlayA_MsgArchive, msg_id);
    Upper_Snprintf(buf, 8, g_WifiPlayA_ErrorCodeFmt, -(g_WifiPlayA_ErrorScreenState));
    WifiPlayB_AsciiToUtf16(wbuf, buf, 8);
    y = g_WifiPlayA_ErrorLayoutY[WifiPlayA_SceneGetCurrent() * 2];
    x = g_WifiPlayA_ErrorLayoutX[WifiPlayA_SceneGetCurrent() * 2];
    WifiPlayB_CanvasDrawGlyph(canvas, x, y, 2, 10, wbuf, 0);
    WifiPlayB_CanvasDrawWrapped(canvas, 13, 60, 230, 94, 2, WifiPlayA_IsTouchInBackButton(), msg);
    WifiPlayB_CanvasFlush(canvas);
}
