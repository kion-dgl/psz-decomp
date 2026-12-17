// FUN_overlay_12__02130314 - readable. matched: src/ov012/FUN_overlay_12__02130314.c
/* Return fade channel 1 for 2D list mode or 0 when leaving 3D model preview. */
#define OV_SELF_02130314
#include "psz_ov012_c.h"

unsigned int CityFacC_ItemCatalog_GetBackFadeChannel(int ctx_addr)
{
  if (*OV012C_S32PTR((ctx_addr + 72))== 0)
    return 1;
  return 0;
}
