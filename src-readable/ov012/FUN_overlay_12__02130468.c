// FUN_overlay_12__02130468 - readable. matched: src/ov012/FUN_overlay_12__02130468.c
/* Release the active mag 3D render handle from the mag manager if present. */
#define OV_SELF_02130468
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_ReleaseMagPreview(char *self)
{
    if(*OV012C_VPPTR((self+ 200))&& MagHolder_HasPrimaryRender(*OV012C_VPPTR((self+ 200)))) {
        MagMgr_ReleaseRender(MagMgr_GetInstance(),*OV012C_VPPTR((self+ 200)));
        *OV012C_VPPTR((self+ 200))=0;
    }
}
