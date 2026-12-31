// FUN_overlay_12__02122f34 - readable. matched: src/ov012/FUN_overlay_12__02122f34.c
/* Read a keycode halfword by bounds-checked linear index from a key grid. */
#define OV_SELF_02122F34
#include "psz_ov012_a.h"

unsigned int CityFacA_KeyGridGetFlat(unsigned int *p, int index) {unsigned short *data=OV_PTR(unsigned short *, p[0]);if(data && index>=0 && index<(int)p[1])return data[index];return 0;}
