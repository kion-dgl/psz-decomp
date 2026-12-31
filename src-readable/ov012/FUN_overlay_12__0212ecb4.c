// FUN_overlay_12__0212ecb4 - readable. matched: src/ov012/FUN_overlay_12__0212ecb4.c
/* Construct the Enemy Bestiary sub-view and collect defeated enemy entries. */
#define OV_SELF_0212ECB4
#include "psz_ov012_b.h"

void *CityFacB_Bestiary_Ctor(unsigned char *self, void *parent) {
    int *table;
    unsigned char *save;
    int i;
    CityFac_Task_Ctor(self,parent,0);
    *OV_U32PTR(self)=OV012B_SYM_U32(g_CityFacB_BestiaryVtbl);
    *OV_S32PTR((self+64))=0;
    *OV_S32PTR((self+68))=-1;
    *OV_S32PTR((self+72))=0;
    *OV_S32PTR((self+76))=0;
    FbMem_ZeroBytes(self+80,138);
    *OV_S32PTR((self+220))=0;
    *OV_S32PTR((self+224))=0;
    CityFac_ScrollState_Reset(self+228);
    *OV_S32PTR((self+244))=-1;
    *OV_S32PTR((self+248))=0;
    *OV_S32PTR((self+252))=0;
    *OV_S32PTR((self+256))=0;
    *OV_S32PTR((self+260))=0;
    *OV_S32PTR((self+264))=0;
    *OV_S32PTR((self+268))=-1;
    table=CityFacB_Catalog_GetEnemyTable(OV_U32PTR((self+76)));
    save=OV_U8PTR(PlayRecord_GetActive())+236;
    for(i=0;i<*OV_S32PTR((self+76));i++) {
        int id=table[i];
        if((*OV_U16PTR((save+4+2*id))&0x7fff)>0) {
            *OV_S16PTR((self+80+2*(*OV_S32PTR((self+72)))))=id;
            (*OV_S32PTR((self+72)))++;
        }
    }
    CityFac_ScrollState_Configure(self+228,*OV_S32PTR((self+72)),5,0);
    CityFac_Task_RequestClose(self,0);
    return self;
}
