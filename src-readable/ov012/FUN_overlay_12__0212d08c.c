// FUN_overlay_12__0212d08c - readable. matched: src/ov012/FUN_overlay_12__0212d08c.c
/* Scan for newly-discovered enemies, quests, and titles and open the popup. */
#define OV_SELF_0212D08C
#include "psz_ov012_b.h"

int CityFacB_CatalogMgr_ScanNewUnlocks(int *self)
{
    char *progress,*profile,*first_profile,*records;Profile *prof;
    int count=0,i,value;
    prof=OV_PTR(Profile *, (OV_CPTR(PlayRecord_GetActive())+236));
    for(i=0;i<69;i++){
        int is_valid;
        if((prof->counts[i]&32767)>0){
            if(!(prof->counts[i]&32768)) is_valid=1; else is_valid=0;
        } else is_valid=0;
        if(is_valid>0){
            prof->counts[i]|=32768;(OV_U8PTR(self))[40+count]=i;count++;
        }
    }
    self[56]=count;
    progress=OV_CPTR(PlayRecord_GetActive())+36;first_profile=PlayRecord_GetActive();profile=first_profile+236;records=OV_CPTR(PlayRecord_GetActive())+604;
    TitleLedger_TryUnlockSlot(records,*OV_S32PTR((profile+144)),~0u,0);
    TitleLedger_TryUnlockSlot(records,*OV_S32PTR((profile+148)),~0u,1);
    TitleLedger_TryUnlockSlot(records,*OV_S16PTR((profile+142)),~0u,2);
    TitleLedger_TryUnlockSlot(records,*OV_U8PTR((profile+160)),~0u,3);
    TitleLedger_TryUnlockSlot(records,*OV_S32PTR((first_profile+236)),~0u,4);
    TitleLedger_TryUnlockSlot(records,*OV_U16PTR((profile+126))&32767,~0u,5);
    TitleLedger_TryUnlockSlot(records,*OV_U16PTR((profile+128))&32767,~0u,6);
    TitleLedger_TryUnlockSlot(records,*OV_U16PTR((profile+134))&32767,~0u,7);
    TitleLedger_TryUnlockSlot(records,*OV_U16PTR((profile+136))&32767,~0u,8);
    TitleLedger_TryUnlockSlot(records,*OV_U16PTR((profile+140))&32767,~0u,9);
    TitleLedger_TryUnlockSlot(records,ItemCatalog_CalcCompletionPct(progress),~0u,10);
    TitleLedger_TryUnlockSlot(records,*OV_U8PTR((profile+153)),~0u,11);
    count=0;for(i=0;i<12;i++)if(*OV_U32PTR((records+720))&(1u<<i)){(OV_U8PTR(self))[109+count]=i;count++;}
    self[57]=count;
    count=0;for(i=0;i<100;i++){
        value=CityFacB_Title_UnlockNextEligible(self);if(value==-1)break;
        (OV_U8PTR(self))[121+count]=value;count++;
    }
    self[58]=count;
    if(!self[56]&&!self[57]&&!self[58])return 0;
    self[9]=CityFacB_UnlockPopup_Create(self,OV_CPTR(self)+40);return 1;
}
