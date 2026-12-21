// FUN_overlay_12__02120cd8 - readable. matched: src/ov012/FUN_overlay_12__02120cd8.c
/* Release hub menu assets, destroy BG holders, and run base destructor. */
#define OV_SELF_02120CD8
#define OV012A_V_CITYFACA_SCREENBASENOOPDTOR_1
#include "psz_ov012_a.h"

void *CityFacA_HubMenuScreenDtorBase(int *self)
{
    int *child;self[0]=(int)g_CityFacA_HubScreenVtbl;CityFacA_HubReleaseAssets(self);
    child=OV_PTR(int *, self[3]);if(child){if(child)OV012A_VCALL_DTOR1(child);self[3]=0;}
    crt_destroy_array(self+1,2,4,UiV6_TouchMenuBaseDtor);CityFacA_ScreenBaseNoOpDtor(self);return self;
}
