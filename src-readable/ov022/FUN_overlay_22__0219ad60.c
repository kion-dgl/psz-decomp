// FUN_overlay_22__0219ad60 - readable. matched: src/ov022/FUN_overlay_22__0219ad60.c
/* Send a status/damage player event from the boss actor to a player slot. */
#define OV_SELF_0219AD60
#include "psz_ov022.h"

unsigned int BossMech_SubSendPlayerEvent(void **self,unsigned int a,unsigned int b)
{
    return PlayerEvent_Send((OV_PTR(void **, self[1]))[3],a,b,0,0);
}
