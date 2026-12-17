// FUN_overlay_12__0212f49c - readable. matched: src/ov012/FUN_overlay_12__0212f49c.c
/* Read the signed enemy catalog identifier from a loaded viewer actor. */
#define OV_SELF_0212F49C
#include "psz_ov012_c.h"

int CityFacC_EnemyViewer_GetEntryId(u32 obj)
{
    return *OV012C_S8PTR((*OV012C_U32PTR((*OV012C_U32PTR((obj + 20))))+ 0));
}
