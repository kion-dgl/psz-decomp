// FUN_overlay_12__021232d8 - readable. matched: src/ov012/FUN_overlay_12__021232d8.c
/* Reset input counters and optionally clear the text buffer and canvas. */
#define OV_SELF_021232D8
#include "psz_ov012_a.h"

void CityFacA_SoftKbdResetInput(int *p, int clear) {int wide=0,i;p[41]=0;p[42]=0;if(clear){(OV_PTR(short *, p))[81]=0;(OV_PTR(short *, p))[80]=0;if((unsigned int)p[0]<=3&&(11&(1<<p[0])))wide=1;if(!wide){if(p[35])for(i=0;i<p[36];i++)(OV_CPTR(p[35]))[i]=0;}else{if(p[34])for(i=0;i<p[36];i++)(OV_PTR(short *, p[34]))[i]=0;}TextBoxCanvas_ClearSurface(p+44,0);}}
