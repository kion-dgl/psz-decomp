// FUN_overlay_12__0213c180 - readable. matched: src/ov012/FUN_overlay_12__0213c180.c
/* Construct the 4-element static array of mission reward entries at overlay load time. */
#define OV_SELF_0213C180
#include "psz_ov012_c.h"

void CityFacC_StaticInit_MissionEntries(void)
{
    crt_construct_array(OV_VPTR(((unsigned int)g_CityFacC_MissionEntryArray)),4,8,CityFacC_MissionEntry_Ctor,0);
}
