// FUN_overlay_12__021262c8 - readable. matched: src/ov012/FUN_overlay_12__021262c8.c
/* Tick the Custom Shop child controller and return to field menu when done. */
#define OV_SELF_021262C8
#include "psz_ov012_a.h"

void CityFacA_CustomShopScreenUpdate(unsigned int *p) {int ready;if(p[1])ready=CityFacA_CustomShopExt_UpdateChild(OV_VPTR(p[1]));else ready=1;if(ready&&!p[2]) {p[2]=1;G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);}}
