// FUN_overlay_12__02125c88 - readable. matched: src/ov012/FUN_overlay_12__02125c88.c
/* Construct a basic modal dialog box with zeroed buffers and default vtable. */
#define OV_SELF_02125C88
#include "psz_ov012_a.h"

void *CityFacA_DialogBoxCtorBasic(char *s, int value, int mode){int i;CityFacA_DialogBase_Ctor(s,g_CityFacA_SharedFacilityCtx,0);OV012A_DEREF_U32(s)=((unsigned int)g_CityFacA_DialogBoxVtbl);OV012A_DEREF_S32(s+64)=0;OV012A_DEREF_S32(s+84)=-1;OV012A_DEREF_S32(s+88)=0;OV012A_DEREF_S32(s+92)=value;OV012A_DEREF_S32(s+96)=0;OV012A_DEREF_S32(s+356)=mode;OV012A_DEREF_S16(s+360)=12;OV012A_DEREF_S16(s+362)=11;for(i=0;i<4;i++)OV012A_DEREF_S32(s+68+4*i)=-1;Mem_FillZeroBytes(s+100,0,256);return s;}
