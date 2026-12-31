// FUN_overlay_12__02124e0c - readable. matched: src/ov012/FUN_overlay_12__02124e0c.c
/* Lazily allocate and return the Password Machine screen singleton. */
#define OV_SELF_02124E0C
#define OV012A_V_G_CITYFACA_PASSSCREENVTBL_1
#define OV012A_V_G_CITYFACA_PASSSCREENINSTANCE_1
#define OV012A_V_PSZ_NEW_1
#include "psz_ov012_a.h"

void *CityFacA_PassMachineGetScreen(void) {if(!g_CityFacA_PassScreenInstance) {unsigned int *p=psz_new(12);if(p) {CityFacA_ScreenBaseCtor(p);p[0]=(unsigned int)g_CityFacA_PassScreenVtbl;p[1]=0;p[2]=0;}g_CityFacA_PassScreenInstance=p;}return g_CityFacA_PassScreenInstance;}
