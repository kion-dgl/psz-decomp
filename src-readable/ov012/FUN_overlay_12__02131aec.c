// FUN_overlay_12__02131aec - readable. matched: src/ov012/FUN_overlay_12__02131aec.c
/* Release the 2D resource handle for a single facility sprite slot index (0..7). */
#define OV_SELF_02131AEC
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_UnloadSlot(int index)
{
    unsigned int *ptr=g_CityFacC_SpriteMgrInst;
    if(ptr && index>=0 && index<8)CityFacC_SpriteMgr_ReleaseHandle(ptr+2+index);
}
