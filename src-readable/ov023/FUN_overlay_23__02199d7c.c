// FUN_overlay_23__02199d7c - readable. matched: src/ov023/FUN_overlay_23__02199d7c.c
/* Query Mother joint 16 transform height, defaulting to 1.0 fx32. */
#define OV_SELF_02199D7C
#include "psz_ov023.h"

void EnemyTower_MotherGetJointHeight(void *p,unsigned int unused,unsigned int *out) {unsigned int transform[12];void *child;*out=4096;child=G9Actor_GetModelSlot(p,0);if(child&&G10_ModelGetJointTransform(child,16,transform,0))*out=transform[10];}
