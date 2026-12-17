// FUN_overlay_12__0212f4a8 - readable. matched: src/ov012/FUN_overlay_12__0212f4a8.c
/* Destroy and free the enemy viewer 3D stage actor host. */
#define OV_SELF_0212F4A8
#include "psz_ov012_c.h"

char *CityFacC_EnemyViewer_HostDelDtor(char *self)
{
    StageActor_BaseDtorV5(self);
    psz_delete(self);
    return self;
}
