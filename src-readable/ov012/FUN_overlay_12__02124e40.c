// FUN_overlay_12__02124e40 - readable. matched: src/ov012/FUN_overlay_12__02124e40.c
/* Configure BG planes and lazily construct the Password Machine UI child. */
#define OV_SELF_02124E40
#include "psz_ov012_a.h"

void CityFacA_PassMachineScreenEnter(void **self){unsigned mask;void *child;G2_SetVisiblePlaneMask(2);OV_REG_U16(0x0400000a)=(OV_REG_U16(0x0400000a)&0x43)|4;G2_SetVisiblePlaneMask(8);OV_REG_U16(0x0400000e)=(OV_REG_U16(0x0400000e)&0x43)|0x190;mask=(OV_REG_U32(0x04001000)&0x1f00)>>8;OV_REG_U32(0x04001000)=(OV_REG_U32(0x04001000)&0xffffe0ff)|((mask|8)<<8);OV_REG_U16(0x0400100e)=(OV_REG_U16(0x0400100e)&0x43)|0x190;if(!self[1]){child=psz_new(76);if(child)child=CityFacA_PassMachineUiCtor(child);self[1]=child;}}
