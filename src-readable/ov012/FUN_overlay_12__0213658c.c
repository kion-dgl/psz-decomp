// FUN_overlay_12__0213658c - readable. matched: src/ov012/FUN_overlay_12__0213658c.c
/* Clear the message popup callback flag at offset 0xcbc of the global message manager. */
#define OV_SELF_0213658C
#include "psz_ov012_c.h"

void CityFacC_PassReward_ClearPopupFlag(void)
{
    char *ptr=g_CityFacC_MsgPopupMgr;
    if(ptr)*OV012C_U32PTR((ptr+ 3260))=0;
}
