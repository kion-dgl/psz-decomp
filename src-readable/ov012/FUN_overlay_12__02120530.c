// FUN_overlay_12__02120530 - readable. matched: src/ov012/FUN_overlay_12__02120530.c
/* Load the shared icon sub-assets required by the quest list menu. */
#define OV_SELF_02120530
#include "psz_ov012_a.h"

void CityFacA_QuestListLoadIcons(int *p) {CityFacA_SharedRes_EnsureSlot(6);CityFacA_SharedRes_EnsureSlot(7);*p=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV_VPTR((unsigned int)g_CityFacA_QuestIconAsset0 + 0u),OV_VPTR((unsigned int)g_CityFacA_QuestIconAsset1 + 0u),1);}
