// FUN_overlay_15__02136168 - readable. matched: src/ov015/FUN_overlay_15__02136168.c
/* Compute font writing direction and draw a string onto a text canvas. */
#define OV_SELF_02136168
#include "psz_ov015_b.h"

void WifiPlayB_DrawCanvasString(char *self,int x,int y,void *text,unsigned int flags,unsigned int count){
 char **font=*OV015B_CPPPPTR((self+28));WifiPlayB_02136168_Direction direction;
 { signed char *p = OV_S8PTR(&direction); p[0] = 0; p[1] = 0; }
 switch(OV_U8((*OV015B_CPPPTR((*font+8)))[7])){
 case 0:case 7:direction.x=1;break;
 case 1:case 2:direction.y=1;break;
 case 3:case 4:direction.x=-1;break;
 case 5:case 6:direction.y=-1;break;
 }
 TextPrinter_DrawString(self+24,x,y,text,flags,count,direction);
}
