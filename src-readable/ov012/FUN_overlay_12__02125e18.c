// FUN_overlay_12__02125e18 - readable. matched: src/ov012/FUN_overlay_12__02125e18.c
/* Construct a single-pane confirm dialog box with shared sprite handle. */
#define OV_SELF_02125E18
#define OV012A_V_G_CITYFACA_CUSTOMSHOPDISPOBJ_1
#define OV012A_ARM_MEM_FILLZEROBYTES
#include "psz_ov012_a.h"

void *CityFacA_DialogBoxCtorSimple(char *s, int value){int i;CityFacA_DialogBase_Ctor(s,g_CityFacA_CustomShopDispObj,0);OV012A_DEREF_U32(s)=((unsigned int)g_CityFacA_DialogBoxVtbl);OV012A_DEREF_S32(s+64)=0;OV012A_DEREF_S32(s+84)=-1;OV012A_DEREF_S32(s+88)=0;OV012A_DEREF_S32(s+92)=value;OV012A_DEREF_S32(s+96)=0;OV012A_DEREF_S32(s+356)=-1;OV012A_DEREF_S16(s+360)=12;OV012A_DEREF_S16(s+362)=11;for(i=0;i<4;i++)(OV_PTR(int *, s+68))[i]=-1;Mem_FillZeroBytes(s+100,0,256);CityFacA_OamPatch_ApplyRecords(OV_VPTR((unsigned int)g_CityFacA_DialogSimpleCfg),13);OV012A_DEREF_S32(s+356)=CityFacA_SharedRes_GetHandle(5);return s;}
