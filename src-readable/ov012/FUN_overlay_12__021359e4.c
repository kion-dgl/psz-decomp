// FUN_overlay_12__021359e4 - readable. matched: src/ov012/FUN_overlay_12__021359e4.c
/* Fill the shop list panel with the player's inventory items and computed sell prices. */
#define OV_SELF_021359E4
#include "psz_ov012_c.h"

int CityFacC_ShopSell_PopulateList(void *self)
{
    if(CityFacC_ShopStock_PollState()==2) {
        char *player,*inv;
        int count,i;
        Config cfg,base;
        inv=EquipBag_GetInstance()+16;
        player=EquipBag_GetInstance();
        count=*OV012C_S16PTR((inv+8));
        i=0;
        base=*(const Config *)((unsigned int)g_CityFacC_ShopSellAuxTemplate);
        for(;i<count;i++) {
            void *item=G8ActionMgr_LookupEntry(inv,i);
            int price=CityFacC_ShopStock_GetSellPriceGlobal(item);
            if(price>0) {
                cfg=base;
                cfg.w[0]=i;
                cfg.w[1]=(i>=0&&i<*OV012C_S16PTR((player+12)))?(*OV012C_VPPPTR((player+8)))[i]!=0:0;
                cfg.w[5]=price;
                CityFacC_ShopList_AddEntryGlobal(item,&cfg);
            }
            
        }
        return 1;
    }
    return 0;
}
