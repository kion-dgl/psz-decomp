// FUN_overlay_12__0212e07c - readable. matched: src/ov012/FUN_overlay_12__0212e07c.c
/* Construct the Item Collection sub-view and tally per-category discovery counts. */
#define OV_SELF_0212E07C
#include "psz_ov012_b.h"

void *CityFacB_ItemCatalog_Ctor(SelfE07C *self, void *owner)
{
    char *stats;
    Progress *progress;
    int excluded,i,j,total,nonzero,sum;
    CityFac_Task_Ctor(self,owner,0);
    self->vtable=g_CityFacB_ItemCatalogVtbl;self->fld_40=0;self->fld_44=12;
    FbMem_ZeroBytes(self->counts,48);FbMem_ZeroBytes(self->visible,48);
    CityFac_ScrollState_Reset(self->menu);self->fb8=1;
    excluded=0;
    for(i=0;i<12;i++)self->visible[i]=1;
    stats=PlayRecord_GetActive()+236;
    self->counts[0]=*OV_S32PTR(stats);self->counts[5]=*OV_S32PTR((stats+144));self->counts[6]=*OV_S32PTR((stats+148));
    self->counts[7]=*OV_S16PTR((stats+142));self->counts[8]=*OV_U8PTR((stats+160));
    progress=OV_PTR(Progress *, (PlayRecord_GetActive()+404));
    {
        unsigned char *f=progress->flags;
        self->counts[9]=f[2];self->counts[10]=f[1];self->counts[11]=progress->flags[0];
        sum=0;for(i=0;i<3;i++)sum+=f[i];
    }
    if(sum==0){self->visible[9]=0;self->visible[10]=0;self->visible[11]=0;excluded+=3;}
    for(i=0;i<3;i++) {
        int index=g_CityFacB_ItemCatalogKindTable[i].index;
        self->counts[index]=0;
        for(j=0;j<29;j++)self->counts[index]+=CityFacB_QuestRecord_GetClearCount(progress,j,g_CityFacB_ItemCatalogKindTable[i].kind);
    }
    { int k,pkt; for(k=0;k<3;k++) { int reached=progress->reach[k]; for(pkt=0;pkt<7;pkt++){if(reached<g_CityFacB_QuestCategoryMap[k][pkt])break;self->counts[4]++;} } }
    total=0;nonzero=0;
    for(i=0;i<3;i++) {
        int index=g_CityFacB_ItemCatalogKindTable[i].index;
        int count_cur=self->counts[index];total+=count_cur;
        if(count_cur==0)self->visible[index]=0;else nonzero++;
    }
    if(nonzero<=1){self->visible[4]=0;self->visible[3]=0;self->visible[2]=0;excluded+=3;}
    else excluded+=3-nonzero;
    self->counts[1]=total;
    CityFac_ScrollState_Configure(self->menu,self->fld_44-excluded,5,0);
    CityFac_Task_RequestClose(self,1);
    return self;
}
