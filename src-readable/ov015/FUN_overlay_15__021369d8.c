// FUN_overlay_15__021369d8 - readable. matched: src/ov015/FUN_overlay_15__021369d8.c
/* Return nonzero when all requested key mask bits released (and lid is open). */
#define OV_SELF_021369D8
#include "psz_ov015_b.h"

int WifiPlayB_IsKeyReleased(unsigned int mask) {
    unsigned short *p;
    if(((*OV015B_REG_EXTKEYIN_PTR)&0x8000)>>15)return 0;
    p=g_WifiPlayB_InputMgr[1];
    return (p[27]&mask)==mask;
}
