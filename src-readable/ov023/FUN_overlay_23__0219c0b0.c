// FUN_overlay_23__0219c0b0 - readable. matched: src/ov023/FUN_overlay_23__0219c0b0.c
/* Set the squared maximum distance bound on a Mother cone query. */
#define OV_SELF_0219C0B0
#include "psz_ov023.h"

void EnemyTower_MotherQuerySetMaxDist(unsigned int *p,int value) {p[2]=(unsigned int)(((long long)value*value+2048)>>12);p[7]|=2;}
