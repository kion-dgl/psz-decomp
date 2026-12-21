// FUN_overlay_12__0213381c - readable. matched: src/ov012/FUN_overlay_12__0213381c.c
/* Construct the shop item info window, initialize its text canvases, and build player proxy. */
#define OV_SELF_0213381C
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CityFacC_ShopInfoWin_Ctor(unsigned *self, void *parent, int mode, int flag)
{
    unsigned cur_player[25];
    int cur_identity;
    void *cur_child;
    CityFacC_FacTask_Ctor(self,parent,1);
    self[0]=((unsigned int)g_CityFacC_ShopInfoWinVtable);self[16]=0;self[17]=-1;self[18]=-1;
    PaletteFade_Ctor(self+19);PaletteFade_Ctor(self+34);PaletteFade_Ctor(self+49);PaletteFade_Ctor(self+64);
    self[83]=-1;self[84]=0;self[85]=0;self[86]=0;self[87]=0;self[88]=flag;
    self[89]=0;self[90]=0;self[91]=0;self[92]=0;self[93]=0;
    BattleItemEntry_Clear(self+79);
    if(mode==0)CityFacC_FacTask_StartFadeOut(self,2);
    else{
        if(mode==2)self[87]=1;
        ((Scope_overlay_12__0213381c *)self)->invoke();
    }
    PSZ_Str16_Init(cur_player);PSZ_Str16_Init(cur_player+4);
    cur_identity=G10_LocalPlayerGetId();
    if(SaveSlot_CopySummaryRecord(EquipBag_GetInstance(),cur_player) && cur_identity!=-1){
        cur_child=psz_new(108);
        if(cur_child)cur_child=CityFacC_ShopInfoWin_InitPlayerProxy(cur_child,cur_player,0);
        self[84]=(unsigned)cur_child;
    }
    return self;
}

#ifdef __cplusplus
}
#endif
