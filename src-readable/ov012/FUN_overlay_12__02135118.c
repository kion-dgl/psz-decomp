// FUN_overlay_12__02135118 - readable. matched: src/ov012/FUN_overlay_12__02135118.c
/* Look up a string entry from table 0 of a loaded shop message bank handle. */
#define OV_SELF_02135118
#include "psz_ov012_c.h"

void *CityFacC_ShopMsg_LookupEntry(const int *obj, int index)
{
    if(*obj!=-1) {
        void *manager=Gp2_MsgMgrGetInstance();
        if(manager)return ResourceTable_LookupEntry(manager,*obj,0,index);
    }
    return 0;
}
