// FUN_overlay_12__02126748 - readable. matched: src/ov012/FUN_overlay_12__02126748.c
/* Allocate confirm dialogs and initialize UI for an Element Synthesis state. */
#define OV_SELF_02126748
#include "psz_ov012_a.h"

void CityFacA_ElemSynthEnterState(char *self, unsigned state){void *p,*text;switch(state){
case 0:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+24)=p;if(p){CityFacA_DialogBoxSetSelection(p,2);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+24),8);}break;
case 1:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+24)=p;if(p){CityFacA_DialogBoxSetSelection(p,3);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+24),8);}break;
case 2:
OV012A_DEREF_S32(self+16)=-1;OV012A_DEREF_S32(self+20)=-1;CityFacA_ElemSynthPopulateWeapons(self);break;
case 3:
OV012A_DEREF_S32(self+20)=-1;CityFacA_ElemSynthPopulateElements(self);break;
case 4:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+24)=p;if(p){text=CityFacA_ElemSynthFormatConfirm(self);CityFacA_DialogBoxSetText(OV012A_DEREF_VPTR(self+24),text);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+24),7);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+24),9);}break;
case 5:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+24)=p;if(p){CityFacA_DialogBoxSetSelection(p,4);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+24),8);}break;
case 6:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+24)=p;if(p){CityFacA_DialogBoxSetSelection(p,22);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+24),8);}break;
case 7:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+24)=p;if(p){text=CityFacA_ElemSynthFormatResult(self);CityFacA_DialogBoxSetText(OV012A_DEREF_VPTR(self+24),text);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+24),8);}break;
case 8:
CityFacA_ItemList_Destroy();break;
}}
