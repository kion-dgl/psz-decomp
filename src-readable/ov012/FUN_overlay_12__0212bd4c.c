// FUN_overlay_12__0212bd4c - readable. matched: src/ov012/FUN_overlay_12__0212bd4c.c
/* Check whether the local bag can fit all items in the partner's offer table. */
#define OV_SELF_0212BD4C
#include "psz_ov012_b.h"

int CityFacB_TradeMgr_CanAcceptPartnerOffer(void *self){return CityFacB_TradeOfferTable_SimulateFit(OV_CPTR(self)+272);}
