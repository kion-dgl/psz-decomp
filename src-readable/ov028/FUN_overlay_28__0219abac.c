// FUN_overlay_28__0219abac - readable. matched: src/ov028/FUN_overlay_28__0219abac.c
/* Forward Izmaela secondary animation events to virtual slot 11. */
#define OV_SELF_0219ABAC
#include "psz_ov028.h"

void EnemyParu_IzmaelaForwardAnimEvent(void *actor, unsigned int event_code)
{
    OV028_VCALL11_EVENT(actor, event_code);
}
