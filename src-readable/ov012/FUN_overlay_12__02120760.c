// FUN_overlay_12__02120760 - readable. matched: src/ov012/FUN_overlay_12__02120760.c
/* Release quest list child widgets, 2D assets, and shared manager hooks. */
#define OV_SELF_02120760
#include "psz_ov012_a.h"

void CityFacA_QuestListCleanup(char *self) { void *p=OV012A_DEREF_VPTR(self+ 3016);if(p){if(p){CityFacA_NpcMenuDtor(p);psz_delete(p);}OV012A_DEREF_VPTR(self+ 3016)=0;}CityFacA_QuestExt_DestroyPreview();G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),self);CityFacA_SharedRes_Destroy();CityFacA_OverlayText_Destroy(); }
