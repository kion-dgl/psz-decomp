// FUN_overlay_21__0219942c - readable. matched: src/ov021/FUN_overlay_21__0219942c.c
/* Sample the world height of a mode-selected Octo Diablo model joint. */
#define OV_SELF_0219942C
#include "psz_ov021.h"

void BossOctoDiablo_QueryJointHeight(int *p,unsigned int mode,int *height) {int matrix[12];*height=4096;switch(mode){case 0:*height+=p[15];break;case 1:if(G10_ModelGetJointTransform(G9Actor_GetModelSlot(p,0),11,matrix,0))*height=matrix[10];break;case 3:case 4:case 5:case 6:if(G10_ModelGetJointTransform(G9Actor_GetModelSlot(p,mode-2),8,matrix,0))*height=matrix[10];break;case 7:case 8:case 9:case 10:if(G10_ModelGetJointTransform(G9Actor_GetModelSlot(p,mode-6),4,matrix,0))*height=matrix[10];break;case 11:case 12:if(G10_ModelGetJointTransform(G9Actor_GetModelSlot(p,mode-6),8,matrix,0))*height=matrix[10];break;case 13:case 14:if(G10_ModelGetJointTransform(G9Actor_GetModelSlot(p,mode-8),4,matrix,0))*height=matrix[10];break;}}
