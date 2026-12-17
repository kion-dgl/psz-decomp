// FUN_overlay_12__02120f48 - readable. matched: src/ov012/FUN_overlay_12__02120f48.c
/* Look up an indexed localized message string from the hub message bank. */
#define OV_SELF_02120F48
#include "psz_ov012_a.h"

void *CityFacA_HubLookupMessage(int *p, int index) {if(p[10]>=0){void *m=Gp2_MsgMgrGetInstance();if(!m)return 0;if(index>=0)return ResourceTable_LookupEntry(m,p[10],0,index);return 0;}return 0;}
