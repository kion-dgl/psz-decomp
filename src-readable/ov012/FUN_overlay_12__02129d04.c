// FUN_overlay_12__02129d04 - readable. matched: src/ov012/FUN_overlay_12__02129d04.c
/* Mark an active trade lobby window as pending close. */
#define OV_SELF_02129D04
#include "psz_ov012_b.h"

void *CityFacB_TradeLobby_SetClosing(unsigned int *self) { if(self[16]==1) self[25]=1; return self; }
