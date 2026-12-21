// FUN_overlay_23__0219c084 - readable. matched: src/ov023/FUN_overlay_23__0219c084.c
/* Set the squared minimum distance bound on a Mother cone query. */
#define OV_SELF_0219C084
#include "psz_ov023.h"

void EnemyTower_MotherQuerySetMinDist(unsigned int *p,int value) {p[1]=(unsigned int)(((long long)value*value+2048)>>12);p[7]|=1;}
