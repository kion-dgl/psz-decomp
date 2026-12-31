// FUN_overlay_12__0212f8d4 - readable. matched: src/ov012/FUN_overlay_12__0212f8d4.c
/* Run the non-deleting destructor for the enemy viewer stage actor host. */
#define OV_SELF_0212F8D4
#include "psz_ov012_c.h"

char *CityFacC_EnemyViewer_HostDtor(char *self)
{
    StageActor_BaseDtorV5(self);
    return self;
}
