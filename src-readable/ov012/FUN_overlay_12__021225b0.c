// FUN_overlay_12__021225b0 - readable. matched: src/ov012/FUN_overlay_12__021225b0.c
/* Build the list of recruitable NPC allies from story flags and active event. */
#define OV_SELF_021225B0
#define OV012A_V_G_CITYFACA_NPCPARTYSTATE_2
#define OV012A_V_G_CITYFACA_NPCSELECTEDIDS_1
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#define OV012A_V_SAVEMGR_GETACTIVERECORD_2
#include "psz_ov012_a.h"

void CityFacA_NpcMenuBuildCandidates(void *self) {
    char *save = OV_CPTR(SaveMgr_GetActiveRecord(EquipBag_GetInstance()));
    int level = OV012A_DEREF_S32(save + 3384);
    char *record = OV_CPTR(G9AreaEventMgr_GetActive(CombatAudio_GetMgr()));
    if (record) {
        int ids[3];
        int extra[3];
        CityFacA_Entry_021225B0 swap;
        int count = 0;
        int rcount; int chosen, last;
        int min; int n;

        for (int i = 0; i < 3; i++) {
            ids[i] = -1;
            extra[i] = -1;
        }
        {
            rcount = OV012A_DEREF_U8(record + 59);
            CityFacA_Rule_021225B0 *rule = *(CityFacA_Rule_021225B0 **)(record + 64);
            if (rule) {
                for (int i = 0; i < rcount; i++, rule++) {
                    if (OV012A_IS_NZ(rule)) {
                        int ok = 0;
                        int a = 0;
                        if (rule->disabled[0] == 0) {
                            int b = 1;
                            if (OV012A_IS_NZ(rule->disabled[1])) b = 0;
                            if (b) a = 1;
                        }
                        if (a) {
                            int c = 0;
                            int lo_ok = 1;
                            if (rule->lo >= 0 && rule->lo > level) lo_ok = 0;
                            if (lo_ok) {
                                int hi_ok = 1;
                                if (rule->hi >= 0 && level > rule->hi) hi_ok = 0;
                                if (hi_ok) c = 1;
                            }
                            if (c) ok = 1;
                        }
                        if (ok) {
                            for (int j = 0; j < 3; j++) {
                                int id = rule->ids[j];
                                if (id != -1) {
                                    int found = 0;
                                    for (int k = 0; k < 3; k++)
                                        if (ids[k] == id) found = 1;
                                    if (!found) {
                                        ids[count] = id;
                                        count++;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        g_CityFacA_NpcPartyState[0] = count;
        {
            int extra_n = NpcPartyMgr_CollectPendingIds(G10_AiMgrGetInstance(), extra);
            for (int i = 0; i < extra_n; i++) {
                int found = 0;
                for (int j = 0; j < 3; j++)
                    if (ids[j] == extra[i]) found = 1;
                if (!found) {
                    ids[count] = extra[i];
                    count++;
                }
            }
        }
        chosen = -1;
        last = -1;
        for (int i = 0; i < 5; i++) {
            int bit = i + 36;
            int in_range;
            int active;
            if (bit < 0) in_range = 0;
            else if (bit >= 256) in_range = 0;
            else in_range = 1;
            if (in_range) {
                if (OV012A_DEREF_U32(save + 3404 + (bit / 32) * 4) & (1 << (bit % 32)))
                    active = 1;
                else
                    active = 0;
            } else
                active = 0;
            if (active) {
                if (i == 2 || i == 3) {
                    last = i;
                    if (chosen == -1) {
                        for (int j = 0; j < count; j++) {
                            int val = ids[j];
                            if (val >= 0 && val == i) {
                                chosen = val;
                                break;
                            }
                        }
                        if (chosen >= 0) {
                            g_CityFacA_NpcCandidateTable[g_CityFacA_NpcPartyState[1]].id = chosen;
                            g_CityFacA_NpcCandidateTable[g_CityFacA_NpcPartyState[1]].enabled = 1;
                            g_CityFacA_NpcPartyState[1]++;
                        }
                    }
                } else {
                    g_CityFacA_NpcCandidateTable[g_CityFacA_NpcPartyState[1]].id = i;
                    g_CityFacA_NpcCandidateTable[g_CityFacA_NpcPartyState[1]].enabled = 1;
                    g_CityFacA_NpcPartyState[1]++;
                }
            }
        }
        if (chosen == -1 && last >= 0) {
            g_CityFacA_NpcCandidateTable[g_CityFacA_NpcPartyState[1]].id = last;
            g_CityFacA_NpcCandidateTable[g_CityFacA_NpcPartyState[1]].enabled = 1;
            g_CityFacA_NpcPartyState[1]++;
        }
        swap.id = -1;
        swap.enabled = 0;
        n = g_CityFacA_NpcPartyState[1];
        if (n > 1) {
            for (int i = 0; i < (n = g_CityFacA_NpcPartyState[1]) - 1; i++) {
                min = i;
                int value = g_CityFacA_NpcCandidateTable[i].id;
                for (int j = i + 1; j < n; j++) {
                    if (g_CityFacA_NpcCandidateTable[j].id < value) {
                        value = g_CityFacA_NpcCandidateTable[j].id;
                        min = j;
                    }
                }
                CityFacA_CopyPoint2I(&swap, &g_CityFacA_NpcCandidateTable[i]);
                CityFacA_CopyPoint2I(&g_CityFacA_NpcCandidateTable[i], &g_CityFacA_NpcCandidateTable[min]);
                CityFacA_CopyPoint2I(&g_CityFacA_NpcCandidateTable[min], &swap);
            }
        }
        for (int i = 0; i < count; i++) {
            if (ids[i] >= 0) {
                int special = 0;
                int id = ids[i];
                g_CityFacA_NpcSelectedIds[g_CityFacA_NpcPartyState[2]] = id;
                for (int j = 0; j < 5; j++) {
                    if (id == g_CityFacA_NpcCandidateTable[j].id) {
                        if (id == 2 || id == 3) special = 1;
                        g_CityFacA_NpcCandidateTable[j].enabled = 0;
                        break;
                    }
                }
                if (special) {
                    for (int j = 0; j < 5; j++) {
                        if (g_CityFacA_NpcCandidateTable[j].id == 2 || g_CityFacA_NpcCandidateTable[j].id == 3)
                            g_CityFacA_NpcCandidateTable[j].enabled = 0;
                    }
                }
                g_CityFacA_NpcPartyState[2]++;
            }
        }
        CityFacA_NpcMenuInitVisibleCount(self, n);
        CityFacA_NpcMenuDrawRoster(self);
    }
}
