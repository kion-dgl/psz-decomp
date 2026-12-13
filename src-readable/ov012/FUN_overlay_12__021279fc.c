// FUN_overlay_12__021279fc - readable. matched: src/ov012/FUN_overlay_12__021279fc.c
/* Release the two custom shop 2D resource handles and reset them to -1. */
#define OV_SELF_021279FC
#define OV012A_V_G2DRESMGR_RELEASEHANDLE_1
#include "psz_ov012_a.h"

void CityFacA_CustomShopResRelease(int *p) {if(p[2]!=-1){G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),p+2);p[2]=-1;}if(p[3]!=-1){G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),p+3);p[3]=-1;}}
