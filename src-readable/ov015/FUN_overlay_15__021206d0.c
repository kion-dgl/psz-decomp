// FUN_overlay_15__021206d0 - readable. matched: src/ov015/FUN_overlay_15__021206d0.c
/* Fill a memory region with a byte value using MI_CpuFill8. */
#define OV_SELF_021206D0
#define OV015A_V_AT1_MI_CPUFILL8_1
#include "psz_ov015_a.h"

void WifiPlayA_MemSet(void *out,unsigned int value,unsigned int size) {AT1_MI_CpuFill8(out,(unsigned char)value,size);}
