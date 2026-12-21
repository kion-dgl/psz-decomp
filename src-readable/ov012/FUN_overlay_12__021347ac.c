// FUN_overlay_12__021347ac - readable. matched: src/ov012/FUN_overlay_12__021347ac.c
/* Construct the shop stock manager and begin async NARC loading for shop kind 0..6. */
#define OV_SELF_021347AC
#include "psz_ov012_c.h"

void *CityFacC_ShopStock_Ctor(int *ctx, int kind)
{
    char cur_path[24];
    void *ptr;
    ctx[0]=0;
    ctx[1]=kind;
    ctx[2]=0;
    ctx[3]=0;
    ctx[4]=0;
    ctx[5]=0;
    ctx[6]=0;
    ctx[7]=0;
    if(kind>=0&&kind<=6) {
        Upper_Snprintf(cur_path,24,g_CityFacC_ShopNarcPathFmt,kind+1);
        ptr=psz_new(132);
        if(ptr)ptr=NARC_Ctor(ptr,OV_VPTR(((unsigned int)g_CityFacC_ShopNarcRootDir)),0);
        ctx[4]=(int)ptr;
        if(ptr) {
            NARC_LoadAsync(ptr,cur_path,0);
            ctx[0]=1;
        }
        
    }
    return ctx;
}
