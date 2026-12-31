// FUN_overlay_12__02125ce4 - readable. matched: src/ov012/FUN_overlay_12__02125ce4.c
/* Construct a modal dialog box with resource bindings and two palette patches. */
#define OV_SELF_02125CE4
#define OV012A_V_G_CITYFACA_CUSTOMSHOPDISPOBJ_1
#define OV012A_ARM_MEM_FILLZEROBYTES
#include "psz_ov012_a.h"

void *CityFacA_DialogBoxCtorTwoPal(int *self, void *resource, int handle, unsigned short a, unsigned short b){CityFacA_Records_02125CE4 records;int i;CityFacA_DialogBase_Ctor(self,g_CityFacA_CustomShopDispObj,0);self[0]=((unsigned int)g_CityFacA_DialogBoxVtbl);self[16]=0;self[21]=-1;self[22]=0;self[23]=(int)resource;self[24]=0;self[89]=handle;(OV_PTR(unsigned short *, self))[180]=a;(OV_PTR(unsigned short *, self))[181]=b;for(i=0;i<4;i++)self[17+i]=-1;Mem_FillZeroBytes(self+25,0,256);records=*(CityFacA_Records_02125CE4 *)((unsigned int)g_CityFacA_DialogTwoPalCfg);records.h[2]=(OV_PTR(unsigned short *, self))[180];records.h[6]=(OV_PTR(unsigned short *, self))[181];CityFacA_OamPatch_SetupPalette(&records,self[89],2);CityFacA_OamPatch_ApplyRecords(OV_VPTR((unsigned int)g_CityFacA_DialogTwoPalData),32);return self;}
