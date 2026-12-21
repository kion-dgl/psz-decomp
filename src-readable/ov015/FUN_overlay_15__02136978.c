// FUN_overlay_15__02136978 - readable. matched: src/ov015/FUN_overlay_15__02136978.c
/* Return nonzero when all requested key mask bits triggered (and lid is open). */
#define OV_SELF_02136978
#include "psz_ov015_b.h"

int WifiPlayB_IsKeyTriggered(unsigned int mask) {
    unsigned short *p;
    if(((*OV015B_REG_EXTKEYIN_PTR)&0x8000)>>15)return 0;
    p=(OV015B_U16PPTR(OV015B_SYM_U32_0(g_WifiPlayB_InputMgr)))[1];
    return (p[25]&mask)==mask;
}
