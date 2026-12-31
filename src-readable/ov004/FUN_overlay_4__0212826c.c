// FUN_overlay_4__0212826c - readable. matched: src/ov004/FUN_overlay_4__0212826c.c
/* Validate and apply a new technique menu state, saving prior state and resetting flags. */
#define OV_SELF_0212826C
#include "psz_ov004.h"

void FieldHud_TechMenuSetState(unsigned int *p,int state) {if(FieldHud_TechMenuIsValidState(p,state)){p[3]=p[2];p[2]=state;p[5]=0;p[6]=0;}}
