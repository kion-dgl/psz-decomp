// FUN_overlay_12__02123ac0 - readable. matched: src/ov012/FUN_overlay_12__02123ac0.c
/* Step the 2D cursor across empty cells to the next valid key in the grid. */
#define OV_SELF_02123AC0
#include "psz_ov012_a.h"

int CityFacA_SoftKbdStepGridCursor(char *self, ov_u32 direction){
 int active=1,x,y;ov_u32 selected;
 do{
  x=CityFacA_SoftKbdGetCursor(self)[3];
  y=CityFacA_SoftKbdGetCursor(self)[4];
  switch(direction){
  case 0:if(!CityFacA_SoftKbdSeekNearestLeft(self,x,y))CityFacA_SoftKbdCursorUp(CityFacA_SoftKbdGetCursor(self));break;
  case 1:if(!CityFacA_SoftKbdSeekNearestRight(self,x,y))CityFacA_SoftKbdCursorDown(CityFacA_SoftKbdGetCursor(self));break;
  case 2:CityFacA_SoftKbdCursorLeft(CityFacA_SoftKbdGetCursor(self));break;
  case 3:CityFacA_SoftKbdCursorRight(CityFacA_SoftKbdGetCursor(self));break;
  default:active=0;break;
  }
  selected=CityFacA_SoftKbdGetHoveredKey(self);
 }while(active&&!CityFacA_SoftKbdIsValidKey(self,selected));
 OV012A_DEREF_U32(self+164)=0;return active;
}
