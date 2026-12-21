// FUN_overlay_15__02131350 - readable. matched: src/ov015/FUN_overlay_15__02131350.c
/* Adjust scroll drag sound volume and pitch from movement distance. */
#define OV_SELF_02131350
#include "psz_ov015_b.h"

void WifiPlayB_UpdateScrollDragAudio(int value) {
    int d=(g_WifiPlayB_ScrollBar)[26]-value;
    int a, b;
    if(d<0)d=-d;
    if(d<2)a=0;
    else if(d<6)a=FX_DivS32(127, 6-d);
    else a=127;
    WifiPlayB_SetSfxVolume(a);
    if(d<2)b=-256;
    else if(d<6)b=FX_DivS32(512, 6-d)-256;
    else b=256;
    WifiPlayB_SetSfxTrackVolume(65535, b);
}
