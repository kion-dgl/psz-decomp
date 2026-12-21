// FUN_overlay_15__0212093c - readable. matched: src/ov015/FUN_overlay_15__0212093c.c
/* Store a status word and parsed beacon entry into an output record. */
#define OV_SELF_0212093C
#include "psz_ov015_a.h"

void WifiPlayA_WcmStoreApEntry(unsigned int *p,void *record,unsigned int state) {p[0]=state;WifiPlayA_WcmParseBeacon(record,p+1);}
