// FUN_overlay_12__02129fc4 - readable. matched: src/ov012/FUN_overlay_12__02129fc4.c
/* Return a pointer to the local player's item inventory bag. */
#define OV_SELF_02129FC4
#include "psz_ov012_b.h"

void *CityFacB_TradeInv_GetPlayerBag(void) { return EquipBag_GetInstance()+16; }
