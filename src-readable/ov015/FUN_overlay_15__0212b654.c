// FUN_overlay_15__0212b654 - readable. matched: src/ov015/FUN_overlay_15__0212b654.c
/* Highlight the selected AP list entry or back button. */
#define OV_SELF_0212B654
#define OV015A_V_G_WIFIPLAYA_APLISTSTATE_5
#include "psz_ov015_a.h"

void WifiPlayA_ApListUpdateCursor(void) {
    unsigned int index=*OV_PTR(unsigned char *, OV015A_U32_ADDR(g_WifiPlayA_ApListState));
    unsigned int mode=index<4?2:3;
    unsigned int offset=index*8;
    WifiPlayA_CursorShowPair(mode,*OV_PTR(unsigned short *, (OV015A_U32_ADDR(g_WifiPlayA_ApListBackRectX)+offset)),*OV_PTR(unsigned short *, (OV015A_U32_ADDR(g_WifiPlayA_ApListBackRectW)+offset)),*OV_PTR(unsigned short *, (OV015A_U32_ADDR(g_WifiPlayA_ApListBackRectY)+offset)));
}
