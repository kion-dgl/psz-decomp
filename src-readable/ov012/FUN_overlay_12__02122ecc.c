// FUN_overlay_12__02122ecc - readable. matched: src/ov012/FUN_overlay_12__02122ecc.c
/* Write a keycode halfword into a bounds-checked (x, y) grid cell. */
#define OV_SELF_02122ECC
#include "psz_ov012_a.h"

void CityFacA_KeyGridSetCell(unsigned int *p, int x, int y, unsigned int value) {unsigned short *data=OV_PTR(unsigned short *, p[0]);unsigned int width;if(!data || x<0)return;width=p[1];if(x>(int)width || y<0 || y>(int)p[2])return;data[(unsigned short)((unsigned int)y*width+(unsigned int)x)]=value;}
