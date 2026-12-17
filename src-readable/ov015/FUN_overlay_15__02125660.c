// FUN_overlay_15__02125660 - readable. matched: src/ov015/FUN_overlay_15__02125660.c
/* Flush and upload the buffered sub-BG tilemap to BG1 VRAM. */
#define OV_SELF_02125660
#define OV015A_V_AT1_DC_FLUSHRANGE_1
#define OV015A_V_G_WIFIPLAYA_SUBBGSCREENBUF_1
#include "psz_ov015_a.h"

void WifiPlayA_SubBgUploadTask(void *task,unsigned unused_data) {void **g=g_WifiPlayA_SubBgScreenBuf;AT1_DC_FlushRange(*g,192);GX_LoadBG1Scr(*g,0,192);WifiPlayB_TaskDestroySelf(1,task);}
