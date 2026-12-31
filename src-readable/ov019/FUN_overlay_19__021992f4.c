// FUN_overlay_19__021992f4 - readable. matched: src/ov019/FUN_overlay_19__021992f4.c
/* Initialize a Dark Falz laser beam descriptor with zero endpoints, unit scale, and cleared flags. */
#define OV_SELF_021992F4
#include "psz_ov019.h"

int *BossDarkFalz_BeamDescInit(int *desc)
{
    desc[0] = 0;
    vec3_set(desc + 1, 0, 0, 0);
    vec3_set(desc + 4, 0, 0, 0);
    vec3_set(desc + 7, DF_FX_ONE, DF_FX_ONE, DF_FX_ONE);
    desc[10] = -1;
    desc[11] = 0;
    desc[12] = 0;
    desc[13] = 0;
    desc[14] = 0;
    desc[15] = 0;
    return desc;
}
