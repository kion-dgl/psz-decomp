// FUN_overlay_15__02130b50 - readable. matched: src/ov015/FUN_overlay_15__02130b50.c
/* Return nonzero when the DS hinge/lid-closed hardware status bit is set. */
#define OV_SELF_02130B50
#include "psz_ov015_b.h"

int WifiPlayB_IsLidClosed(void) {return (((*OV015B_REG_EXTKEYIN_PTR)&0x8000)>>15)!=0;}
