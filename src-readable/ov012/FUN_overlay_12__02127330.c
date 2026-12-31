// FUN_overlay_12__02127330 - readable. matched: src/ov012/FUN_overlay_12__02127330.c
/* Allocate confirm dialogs and initialize UI for a Weapon Fortification state. */
#define OV_SELF_02127330
#include "psz_ov012_a.h"

void CityFacA_FortifyEnterState(char *self, unsigned state){void *p,*text;switch(state){
case 0:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+16)=p;if(p){CityFacA_DialogBoxSetSelection(p,10);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),8);}break;
case 1:
OV012A_DEREF_S32(self+20)=-1;OV012A_DEREF_S32(self+24)=-1;CityFacA_FortifyPopulateWeapons(self);break;
case 2:
OV012A_DEREF_S32(self+24)=-1;p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+16)=p;if(p){CityFacA_DialogBoxSetSelection(p,11);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),12);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),13);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),14);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),15);}break;
case 3:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+16)=p;if(p){text=CityFacA_FortifyFormatConfirm(self);CityFacA_DialogBoxSetText(OV012A_DEREF_VPTR(self+16),text);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),7);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),9);}break;
case 4:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+16)=p;if(p){CityFacA_DialogBoxSetSelection(p,4);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),8);}break;
case 5:
p=HeapSys_AllocSmall(364);if(p)p=CityFacA_DialogBoxCtorSimple(p,OV012A_DEREF_VPTR(self+12));OV012A_DEREF_VPTR(self+16)=p;if(p){text=CityFacA_FortifyFormatResult(self);CityFacA_DialogBoxSetText(OV012A_DEREF_VPTR(self+16),text);CityFacA_DialogBoxAddOption(OV012A_DEREF_VPTR(self+16),8);}break;
case 6:
CityFacA_ItemList_Destroy();break;
}}
