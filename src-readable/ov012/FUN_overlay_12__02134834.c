// FUN_overlay_12__02134834 - readable. matched: src/ov012/FUN_overlay_12__02134834.c
/* Free the generated stock buffer, async NARC loader, and RNG state for the stock manager. */
#define OV_SELF_02134834
#include "psz_ov012_c.h"

void *CityFacC_ShopStock_Dtor(int *self)
{
    int *cur_child;void *rng;
    if(self[3])psz_delete_buf(OV_VPTR(self[3]));
    cur_child=OV012C_S32PTR(self[4]);if(cur_child){if(cur_child)OV012C_VDESTROY(cur_child);}
    rng=OV_VPTR(self[7]);if(rng){if(rng){RangeState_NullDtor(rng);psz_delete(rng);}}
    return self;
}
