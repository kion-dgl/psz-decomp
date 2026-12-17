// FUN_overlay_12__02123a4c - readable. matched: src/ov012/FUN_overlay_12__02123a4c.c
/* Move the keyboard cursor in a direction and swap pages when crossing bounds. */
#define OV_SELF_02123A4C
#define OV012A_V_CITYFACA_SOFTKBDGETLAYOUTMODE_1
#include "psz_ov012_a.h"

int CityFacA_SoftKbdMoveCursor(char *self, int direction){
 ov_u32 old,current;if(OV012A_DEREF_U32(self)==3)return 0;
 old=CityFacA_SoftKbdGetLayoutMode(self);
 OV012A_DEREF_S32(self+152)=(int)(OV012A_DEREF_U32(self+152)+1u)%2;
 current=CityFacA_SoftKbdGetLayoutMode(self);
 CityFacA_SoftKbdSwitchPageGfx(self,old,current);
 if(CityFacA_SoftKbdGetHoveredKey(self)==65535)CityFacA_SoftKbdStepGridCursor(self,0);
 OV012A_DEREF_S16(self+252)=direction?2:-2;OV012A_DEREF_U32(self+164)=0;return 1;
}
