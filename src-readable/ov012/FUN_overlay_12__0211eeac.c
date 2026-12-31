// FUN_overlay_12__0211eeac - readable. matched: src/ov012/FUN_overlay_12__0211eeac.c
/* Release quest detail canvas resource handles and palette fade state. */
#define OV_SELF_0211EEAC
#include "psz_ov012_a.h"

void *CityFacA_QuestDetailCanvasDtor(char *p) {G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),p);G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),p+4);PaletteFade_NullCallback(p+28);return p;}
