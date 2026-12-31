// FUN_overlay_12__0211ee78 - readable. matched: src/ov012/FUN_overlay_12__0211ee78.c
/* Construct the quest detail text canvas and load its graphic assets. */
#define OV_SELF_0211EE78
#include "psz_ov012_a.h"

int *CityFacA_QuestDetailCanvasCtor(int *p) {int i;p[3]=-1;p[4]=0;(OV_PTR(short *, p))[10]=0;(OV_PTR(short *, p))[11]=0;p[6]=0;PaletteFade_Ctor(p+7);for(i=0;i<2;i++)p[i]=-1;CityFacA_QuestDetailCanvasInit(p);return p;}
