// FUN_overlay_12__02121e14 - readable. matched: src/ov012/FUN_overlay_12__02121e14.c
/* Enqueue a room-sync command for the accepted quest and apply NPC party. */
#define OV_SELF_02121E14
#include "psz_ov012_a.h"

void CityFacA_GuildEnqueueRoomSync(struct CityFacA_Obj_02121E14 *p, int a, int b) {
    StageCmdQueue_EnqueueSyncRoom(g_FieldMenuCtrl, b, a, p->arr[p->count - 1], 0);
    CityFacA_NpcPartySyncSelections();
}
