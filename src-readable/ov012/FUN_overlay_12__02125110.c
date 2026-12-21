// FUN_overlay_12__02125110 - readable. matched: src/ov012/FUN_overlay_12__02125110.c
/* Construct the Password Machine UI controller, soft keyboard, and MAC voucher. */
#define OV_SELF_02125110
#define OV012A_ARM_MEM_FILLZEROBYTES
#define OV012A_V_CITYFACA_SOFTKBDCREATE_1
#include "psz_ov012_a.h"

void *CityFacA_PassMachineUiCtor(char *s){int config[2];OV012A_DEREF_U32(s)=((unsigned int)g_CityFacA_PassUiVtbl);OV012A_DEREF_S32(s+4)=0;OV012A_DEREF_S32(s+8)=0;CityFacA_PassMachineResHolderCtor(s+12);OV012A_DEREF_S32(s+40)=0;OV012A_DEREF_S32(s+44)=0;OV012A_DEREF_S32(s+64)=-1;OV012A_DEREF_S32(s+68)=0;OV012A_DEREF_S32(s+72)=0;Mem_FillZeroBytes(s+48,0,16);config[0]=0;config[1]=-1;config[0]=3;config[1]=2;CityFacA_SoftKbdCreate(config);CityFacA_PassMachineLoadAssets(s+12);CityFacA_PassMachineBuildVoucher(s);CityFacA_PassMachineSetState(s,0);return s;}
