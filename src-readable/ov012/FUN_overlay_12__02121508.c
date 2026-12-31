// FUN_overlay_12__02121508 - readable. matched: src/ov012/FUN_overlay_12__02121508.c
/* Close and clear the active guild counter scene singleton if present. */
#define OV_SELF_02121508
#define OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_3
#include "psz_ov012_a.h"

void CityFacA_GuildCloseSingleton(void){CityFacA_Object_02121508 *self=*(CityFacA_Object_02121508 * *)g_CityFacA_GuildSceneInstance;if(self){self->vtable->close(self);*(CityFacA_Object_02121508 * *)g_CityFacA_GuildSceneInstance=0;}}
