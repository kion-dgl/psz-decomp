// FUN_overlay_4__02129eb8 - readable. matched: src/ov004/FUN_overlay_4__02129eb8.c
/* Release the minimap 2D resource handle and reset non-retained marker groups. */
#define OV_SELF_02129EB8
#include "psz_ov004.h"

void FieldHud_MinimapReleaseRes(unsigned int *p) {G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),p+200);FieldHud_MinimapResetGroups(p,3);}
