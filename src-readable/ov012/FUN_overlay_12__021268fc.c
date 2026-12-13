// FUN_overlay_12__021268fc - readable. matched: src/ov012/FUN_overlay_12__021268fc.c
/* Populate the Element Synthesis list with eligible weapons from the bag. */
#define OV_SELF_021268FC
#define OV012A_V_COMBATITEMDB_GETWEAPONGRINDREC_4
#define OV012A_V_G8ACTIONMGR_LOOKUPENTRY_1
#define OV012A_V_CITYFACA_ELEMSYNTHCALCCOST_1
#include "psz_ov012_a.h"

void CityFacA_ElemSynthPopulateWeapons(char *self){
 CityFacA_Resource_021268FC *r=*(CityFacA_Resource_021268FC **)(self+12);void *surface=r->table->surface(r);
 char *manager; char *player;
 int count; char *inventory;
 int i; CityFacA_Config_021268FC current, base;
 CityFacA_Key_021268FC key;
 if(surface){char *text;TextBoxCanvas_FillSurfaceRect(surface,18,177,210,10);r=*(CityFacA_Resource_021268FC **)(self+12);text=r->table->text(r,18);TextLayer_DrawControlStr(surface,text,18,177,2);}
 CityFacA_ItemList_ResetBuckets();CityFacA_ItemList_ClearBucketMeta();manager=g_CityFacA_CustomShopDispObj;if(manager)OV012A_DEREF_S32(manager+144)=0;
 inventory=EquipBag_GetInstance()+16;player=EquipBag_GetInstance();count=OV012A_DEREF_S16(inventory+8);
 i=0;
 base=g_CityFacA_ElemSynthWepCols;
 for(;i<count;i++){unsigned char *item=G8ActionMgr_LookupEntry(inventory,i);if(!EquipItem_IsEmpty(item)&&CityFacA_ElemSynthIsWeaponValid(self,item)){
 int value;key=*(const CityFacA_Key_021268FC *)item;
 if(CombatItemDB_GetWeaponGrindRec(&key)){value=CityFacA_ElemSynthCalcCost(self,item);if(value){current=base;current.words[0]=i;
 current.words[1]=(i>=0&&i<OV012A_DEREF_S16(player+12))?(*(void ***)(player+8))[i]!=0:0;
 current.words[5]=value;CityFacA_ItemList_SetEntry(item,&current);}}
 }}
}
