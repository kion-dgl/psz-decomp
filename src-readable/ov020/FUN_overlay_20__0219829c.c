// FUN_overlay_20__0219829c - readable. matched: src/ov020/FUN_overlay_20__0219829c.c
/* Resolve world Y height for body center or head/tail model joints by part mode. */
#define OV_SELF_0219829C
#include "psz_ov020.h"

void BossReyburn_GetPartWorldHeight(int *p,unsigned int mode,int *height) {int matrix[12];void *component;*height=4096;component=G9Actor_GetModelSlot(p,0);switch(mode){case 0:*height+=p[15];break;case 1:case 2:if(G10_ModelGetJointTransform(component,12,matrix,0))*height=matrix[10];break;case 3:if(G10_ModelGetJointTransform(component,18,matrix,0))*height=matrix[10];break;}}
