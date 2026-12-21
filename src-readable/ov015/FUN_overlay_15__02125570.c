// FUN_overlay_15__02125570 - readable. matched: src/ov015/FUN_overlay_15__02125570.c
/* Release any active selection highlight bracket sprites. */
#define OV_SELF_02125570
#define OV015A_V_G_WIFIPLAYA_CURSORSPRITES_1
#include "psz_ov015_a.h"

void WifiPlayA_CursorClear(void) {void ***g=g_WifiPlayA_CursorSprites;int i;for(i=0;i<4;i++){void *p=(*g)[i];if(p){WifiPlayB_SpriteDestroy(p);(*g)[i]=0;}}}
