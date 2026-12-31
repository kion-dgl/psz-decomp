// FUN_overlay_12__02120b38 - readable. matched: src/ov012/FUN_overlay_12__02120b38.c
/* Run the storage sub-facility base destructor and free the instance. */
#define OV_SELF_02120B38
#include "psz_ov012_a.h"

char *CityFacA_StorageScreenDtorDel(char *self)
{
    CityFacA_ScreenBaseNoOpDtor(self);
    psz_delete(self);
    return self;
}
