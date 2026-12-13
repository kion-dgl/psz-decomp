// FUN_overlay_15__02120918 - readable. matched: src/ov015/FUN_overlay_15__02120918.c
/* Copy an SSID length and byte string into a WCM search buffer. */
#define OV_SELF_02120918
#include "psz_ov015_a.h"

void WifiPlayA_WcmCopySsid(unsigned int *source,char *out) {AT1_MI_CpuFill16(0,out+12,32);OV_U16_AT(out, 10)=source[0];AT1_MI_CpuCopy8(source+1,out+12,OV_U16_AT(out, 10));}
