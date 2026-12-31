// FUN_overlay_16__0212030c - readable. matched: src/ov016/FUN_overlay_16__0212030c.c
/* Return a pointer to the global MoviePlayer singleton instance. */
#define OV_SELF_0212030C
#include "psz_ov016.h"

void *MoviePlayer_GetInstance(void)
{
    return OV_VPTR(OV_U32(g_MoviePlayer_Instance));
}
