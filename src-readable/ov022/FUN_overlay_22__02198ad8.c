// FUN_overlay_22__02198ad8 - readable. matched: src/ov022/FUN_overlay_22__02198ad8.c
/* Step the Humilias core yaw toward the specified player slot by a fixed turn rate. */
#define OV_SELF_02198AD8
#include "psz_ov022.h"

unsigned short BossMech_CoreStepYawToPlayer(int *p,int index)
{
    unsigned short angle=(OV_PTR(unsigned short *, p))[21];
    int *target=BossMech_FindActivePlayer(index,0);
    if(target)angle=AT1_FX_Atan2Idx(target[45]-p[4],target[47]-p[6]);
    return BossMech_AngleStepToward((OV_PTR(unsigned short *, p))[21],angle,273);
}
