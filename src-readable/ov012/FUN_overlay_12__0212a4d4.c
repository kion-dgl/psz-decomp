// FUN_overlay_12__0212a4d4 - readable. matched: src/ov012/FUN_overlay_12__0212a4d4.c
/* Release the heap buffer storing the pre-trade inventory snapshot. */
#define OV_SELF_0212A4D4
#include "psz_ov012_b.h"

void *CityFacB_TradeBackup_FreeBuf(void **self) { if(self[0]) { psz_delete_buf(self[0]); self[0]=0; } return self; }
