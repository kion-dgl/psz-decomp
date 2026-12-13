// FUN_overlay_12__02134874 - readable. matched: src/ov012/FUN_overlay_12__02134874.c
/* Return whether the network session is currently ready for field transitions. */
#define OV_SELF_02134874
#include "psz_ov012_c.h"

int CityFacC_ShopStock_IsNetFieldReady(void)
{
    return NetSession_IsReadyForField()!=0;
}
