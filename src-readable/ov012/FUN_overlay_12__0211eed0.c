// FUN_overlay_12__0211eed0 - readable. matched: src/ov012/FUN_overlay_12__0211eed0.c
/* Configure the quest detail text surface from its template and load assets. */
#define OV_SELF_0211EED0
#define OV012A_V_TEXTCANVAS_INITFROMDESC_2
#include "psz_ov012_a.h"

void CityFacA_QuestDetailCanvasInit(char *p) {CityFacA_T_0211EED0 t;PaletteFade_UploadBlackPltt(p+28,1);t=*(CityFacA_T_0211EED0 *)((unsigned int)g_CityFacA_QuestCanvasDesc);TextCanvas_InitFromDesc(p+28,&t);TextBoxCanvas_ClearSurface(p+28,0);CityFacA_QuestDetailLoadAssets(p);}
