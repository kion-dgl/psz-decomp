// FUN_overlay_20__02198584 - readable. matched: src/ov020/FUN_overlay_20__02198584.c
/* Forward incoming network command payload bytes to the attached AI host. */
#define OV_SELF_02198584
#include "psz_ov020.h"

void *BossReyburn_RecvCommandPacket(void **actor_slots, char *packet)
{
    return OV020_CALL_RECV_THUNK(actor_slots[4], packet + 12);
}
