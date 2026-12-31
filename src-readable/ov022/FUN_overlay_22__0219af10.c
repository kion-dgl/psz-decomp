// FUN_overlay_22__0219af10 - readable. matched: src/ov022/FUN_overlay_22__0219af10.c
/* Transition an active field prop/effect handle into fade-out mode 5. */
#define OV_SELF_0219AF10
#include "psz_ov022.h"

void BossMech_SubFadeOutEffect(void **p,unsigned int handle)
{
    void *child=HandleTable_ResolveObject(p[1],handle);
    if(child) G9Effect_SetMode(child,5);
}
