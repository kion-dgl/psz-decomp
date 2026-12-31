// FUN_overlay_12__02136600 - readable. matched: src/ov012/FUN_overlay_12__02136600.c
/* Fetch up to 4 reward items for the active completed mission from the mission database. */
#define OV_SELF_02136600
#include "psz_ov012_c.h"

void CityFacC_PassReward_LoadMissionRewards(Obj *self)
{
    char *cur_pending = QuestSave_GetModeState();
    void *cur_mission = G8MissionDB_FindRow(CombatAudio_GetMgr(), *OV012C_S32PTR((cur_pending + 8)), *OV012C_S8PTR((cur_pending + 12)));
    if (cur_mission) {
        unsigned char *reward = OV_U8PTR(G8MissionRow_GetReward(cur_mission, *OV012C_S8PTR((cur_pending + 13))));
        int count = reward[8];
        if (count > 0) {
            char *list;
            if (count > 4)
                count = 4;
            list = *OV012C_CPPPTR((reward + 4));
            if (list) {
                char *inv = EquipBag_GetInstance() + 16;
                int idx;
                for (idx = 0; idx < count; idx++) {
                    Record item, tmp;
                    Slot *dst;
                    ItemRecord_BuildFromPreset(&tmp, list + 12 * idx);
                    item = tmp;
                    dst = &self->slots[idx];
                    dst->id = item.id;
                    dst->payload = item.payload;
                    dst->full = (ItemBag_HasItem(inv, &item) == 0);
                }
                self->count = count;
            }
        }
        self->meseta = *OV012C_S32PTR(reward);
    }
}
