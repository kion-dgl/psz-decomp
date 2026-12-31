// FUN_overlay_17__02124ab8 - readable. matched: src/ov017/FUN_overlay_17__02124ab8.c
/* Script command IsExistAPC(chara_id): map script NPC ID to AI partner ID and push whether in party. */
#define OV_SELF_02124AB8
#include "psz_ov017.h"

void StoryCmd_IsExistAPC(void *vm)
{
    int chara_id = StoryScript_PopInt(vm);
    int is_present = 0;
    int npc_kind = 5;

    if (chara_id == 1)
        npc_kind = 0;
    else if (chara_id == 2)
        npc_kind = 1;
    else if (chara_id == 3)
        npc_kind = 2;
    else if (chara_id == 4)
        npc_kind = 3;
    else if (chara_id == 6 || chara_id == 22)
        npc_kind = 4;
    if (npc_kind != 5) {
        int party_npcs[3];
        int npc_count, idx;

        FbMem_ZeroBytes(party_npcs, 12);
        npc_count = NpcPartyMgr_CollectPendingIds(G10_AiMgrGetInstance(), party_npcs);
        for (idx = 0; idx < npc_count; idx++) {
            if (party_npcs[idx] == npc_kind)
                is_present = 1;
        }
    }
    StoryScript_PushInt(vm, is_present);
}
