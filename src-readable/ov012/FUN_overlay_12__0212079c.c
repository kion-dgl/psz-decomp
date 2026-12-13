// FUN_overlay_12__0212079c - readable. matched: src/ov012/FUN_overlay_12__0212079c.c
/* Construct the two background layer holders and configure guild BG screens. */
#define OV_SELF_0212079C
#include "psz_ov012_a.h"

void *CityFacA_GuildBgHolderCtor(void *self){crt_construct_array(self,2,4,(CityFacA_Lifecycle_0212079C)((unsigned int)g_BgHolderCtorThumb + 0u),(CityFacA_Lifecycle_0212079C)((unsigned int)g_BgHolderDtorThumb + 0u));CityFacA_GuildBgSetupLayers(self);return self;}
