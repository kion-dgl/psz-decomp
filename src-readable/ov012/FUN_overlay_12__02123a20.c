// FUN_overlay_12__02123a20 - readable. matched: src/ov012/FUN_overlay_12__02123a20.c
/* Delete the previous character from the input buffer or signal cancel if empty. */
#define OV_SELF_02123A20
#include "psz_ov012_a.h"

int CityFacA_SoftKbdBackspace(char *p) {if(OV012A_DEREF_S16(p+ 162)>0){OV012A_DEREF_U32(p+ 164)=1;OV012A_DEREF_S16(p+ 160)=0;--OV012A_DEREF_S16(p+ 162);}else OV012A_DEREF_U32(p+ 164)=3;return 1;}
