// FUN_overlay_20__02199c98 - readable. matched: src/ov020/FUN_overlay_20__02199c98.c
/* Advance active AI sequence steps, consume queued commands, and select next boss actions. */
#define OV_SELF_02199C98
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_AiHostUpdate(void *self) {
    void *owner, *sequence;
    char *state;
    int delta, action;
    struct {
        signed char flags;
        signed char action;
        char pad0[2];
        int target;
        char pad1[20];
        signed char f1c;
        char pad2[7];
        int x24;
        int x28;
        char pad3[4];
    } command;

    if ((OV_S32_AT(self, 0x2c) & 1) ? 1 : 0) return;
    owner = OV_VPTR_AT(self, 4);
    delta = G8EnemyActor_GetSpeed(owner);
    BossReyburn_AiUpdateTarget(self);
    state = OV_CPTR(self) + 292;
    if ((OV_S8_AT(self, 0x30) & 1) ? 1 : 0) {
        if (OV_S32_AT(state, 4) == -1 || ((OV_S32_AT(self, 8) == OV_S32_AT(self, 0x10)) ? 1 : 0)) {
            OV_S32_AT(state, 4)++;
            sequence = OV_CPTR(OV_VPTR_AT(self, 0x11c)) + 8 * OV_S32_AT(state, 0);
            if (OV_S32_AT(state, 4) >= OV_S32_AT(sequence, 4)) {
                if ((OV_S8_AT(self, 0x30) & 2) ? 1 : 0) OV_S32_AT(self, 0xb4) = g_BossReyburn_AiTimerParams[1];
                if ((OV_S8_AT(self, 0x30) & 4) ? 1 : 0) OV_S32_AT(self, 0xb0) = g_BossReyburn_AiTimerParams[0];
                action = OV_S32_AT(state, 0);
                if ((unsigned int)(action - 9) <= 1) OV_S32_AT(self, 0xc8) = 0;
                else if (action == 11) OV_S32_AT(self, 0xc8) = 1;
                if (OV_S32_AT(state, 0) == 1 || OV_S32_AT(state, 0) == 12) OV_S32_AT(self, 0xa0) = 0;
                if (OV_S32_AT(state, 0) == 2) OV_S32_AT(self, 0x9c) = 0;
                if (OV_S32_AT(state, 0) == 6 || OV_S32_AT(state, 0) == 0) OV_S32_AT(self, 0xbc) = g_BossReyburn_AiTimerParams[2];
                if (OV_S32_AT(state, 0) == 8 || OV_S32_AT(state, 0) == 14) {
                    if (((OV_S32_AT(owner, 0xec) & 0x40) ? 1 : 0) && FieldRng_RollPercentChance(50)) OV_S32_AT(self, 0xac) = 0;
                    else {
                        OV_S32_AT(self, 0xa8) = 0;
                        OV_S32_AT(self, 0xac) = 0;
                    }
                }
                if (OV_S32_AT(state, 0) == 4) OV_S32_AT(self, 0xac) = 0;
                if (OV_S32_AT(state, 0) == 0) {
                    FieldChatMgr_ForwardDefault(G10_AiMgrGetInstance(EnemyPoolMgr_UnlockPartyActors(g_BossReyburn_EnemyPoolMgr)), OV_S32_AT(owner, 0xc));
                    OV_S32_AT(owner, 0xec) |= 0x100;
                }
                BossReyburn_CommandClear(OV_CPTR(self) + 48);
                StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x104));
            } else
                StageStateMachine_QueueNext(self, (OV_PTR(void **, OV_VPTR_AT(sequence, 0)))[OV_S32_AT(state, 4)]);
        }
    } else if ((OV_S8_AT(self, 0x60) & 1) ? 1 : 0) {
        BossReyburn_CommandCopy(OV_CPTR(self) + 48, OV_CPTR(self) + 96);
        BossReyburn_CommandClear(OV_CPTR(self) + 96);
        OV_S32_AT(state, 0) = OV_S8_AT(self, 0x31);
        OV_S32_AT(state, 4) = -1;
        OV_S32_AT(self, 0xc4) = 0;
    } else if (BossReyburn_AiCanIssueCommand(self) && !OV_S32_AT(self, 0xc4)) {
        Mem_FillZeroBytes(&command, 0, 48);
        command.target = -1;
        command.action = -1;
        if ((OV_S32_AT(self, 0xb4) <= g_BossReyburn_ZeroFx) ? 1 : 0) {
            command.flags |= 1;
            command.flags |= 2;
            command.f1c = (signed char)FieldRand_Mod(2);
            command.x24 = FieldRand_Mod(0xc000) - 0x6000;
            command.x28 = FieldRand_Mod(0x22000) - 0x11000;
            if (OV_S32_AT(self, 0xc8)) command.action = ((OV_S32_AT(owner, 0xec) & 0x40) ? 1 : 0) ? 10 : 9;
            else command.action = 11;
        } else if ((OV_S32_AT(self, 0xb0) <= g_BossReyburn_ZeroFx) ? 1 : 0)
            BossReyburn_AiPickCooldownAction(self, &command);
        else
            BossReyburn_AiPickProximityAction(self, &command);
        if ((command.flags & 1) ? 1 : 0) {
            if (command.target == -1) command.target = OV_S32_AT(self, 0xc0);
            BossReyburn_SendActionPacket(owner, &command);
            OV_S32_AT(self, 0xc4) = 1;
        }
    }
    OV_S32_AT(self, 0xb8) -= 4096;
    OV_S32_AT(self, 0xb0) -= delta;
    OV_S32_AT(self, 0xb4) -= delta;
    OV_S32_AT(self, 0xbc) -= delta;
}

#ifdef __cplusplus
}
#endif
