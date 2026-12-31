// FUN_overlay_12__02129fd8 - readable. matched: src/ov012/FUN_overlay_12__02129fd8.c
/* Return the active save-record pointer for the local player. */
#define OV_SELF_02129FD8
#include "psz_ov012_b.h"

unsigned int CityFacB_TradeInv_GetSaveRecord(void) { return SaveMgr_GetActiveRecord(EquipBag_GetInstance()); }
