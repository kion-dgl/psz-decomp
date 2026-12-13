// FUN_overlay_12__0212bd6c - readable. matched: src/ov012/FUN_overlay_12__0212bd6c.c
/* Remove the local player's staged offer items from the local inventory. */
#define OV_SELF_0212BD6C
#include "psz_ov012_b.h"

int CityFacB_TradeMgr_RemoveLocalOffer(void *self){return CityFac_TradeOffer_RemoveLocal(OV_CPTR(self)+112);}
