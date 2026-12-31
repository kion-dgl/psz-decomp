// FUN_overlay_15__02120884 - readable. matched: src/ov015/FUN_overlay_15__02120884.c
/* Write a tag value and mark a WCM access-point header valid. */
#define OV_SELF_02120884
#include "psz_ov015_a.h"

int WifiPlayA_WcmSetApTag(unsigned int value,char *record) { *OV_PTR(unsigned int *, record)=value; OV_U16_AT(record, 4)=1; return 1; }
