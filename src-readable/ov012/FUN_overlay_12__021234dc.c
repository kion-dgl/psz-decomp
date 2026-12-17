// FUN_overlay_12__021234dc - readable. matched: src/ov012/FUN_overlay_12__021234dc.c
/* Return the active key-grid pointer for the current keyboard page and mode. */
#define OV_SELF_021234DC
#include "psz_ov012_a.h"

unsigned int CityFacA_SoftKbdGetActiveGrid(unsigned int *p) {int mode=(int)p[37];if(mode==0){int index=(int)p[38];if(index>=0 && index<2)return ((CityFacA_Record_021234dc_021234DC *)p)[index].field[3];}else if(mode==1)return p[15];return 0;}
