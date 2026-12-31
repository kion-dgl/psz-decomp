// FUN_overlay_12__02133aa4 - readable. matched: src/ov012/FUN_overlay_12__02133aa4.c
/* Invoke the virtual destructor on the global shop item info window and clear its pointer. */
#define OV_SELF_02133AA4
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_DestroyGlobal(void)
{
    Object *self=*(Object * *)g_CityFacC_ShopInfoWinInst;
    if(self) {
        if(self)self->vtable->destroy(self);
        *(Object * *)g_CityFacC_ShopInfoWinInst=0;
    }
}
