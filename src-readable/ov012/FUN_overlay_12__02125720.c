// FUN_overlay_12__02125720 - readable. matched: src/ov012/FUN_overlay_12__02125720.c
/* Look up an indexed localized message string from the Password Machine bank. */
#define OV_SELF_02125720
#include "psz_ov012_a.h"

void *CityFacA_PassMachineLookupMsg(int *p, int index) {if(p[1]>=0){void *m=Gp2_MsgMgrGetInstance();if(!m)return 0;if(index>=0)return ResourceTable_LookupEntry(m,p[1],0,index);return 0;}return 0;}
