// FUN_overlay_21__02199f84 - readable. matched: src/ov021/FUN_overlay_21__02199f84.c
/* Drive Octo Diablo's multi-phase state machine, phase transition, and queued commands. */
#define OV_SELF_02199F84
#define OV_ARM_02001540
#include "psz_ov021.h"

typedef struct {
    unsigned char pad[0x90];
    int arr[4];
} Self_02199f84;

void BossOctoDiablo_AiUpdate(void *self) {
    enum { E0 = 0, E1 = 1 };
    void *owner = OV_VPTR_AT(self, 4);
    int action, i;
    char command[8];

    if (OV_S32_AT(self, 0xf4) && OV_S32_AT(self, 0xf8)) {
        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x7c));
        OV_S32_AT(self, 0x2c) |= 1;
    }
    if (!OV_S32_AT(owner, 0xd4) && OV_S16_AT(owner, 0x18) / 2 >= OV_S32_AT(owner, 0x34) && !OV_S32_AT(self, 0xd4))
        OV_S32_AT(self, 0xd4) = 1;
    if ((OV_S32_AT(self, 8) == OV_S32_AT(self, 0x10)) ? E1 : E0) {
        if (GameConfig_IsLocalPlayerContext(g_BossOctoDiablo_GameConfig)) BossOctoDiablo_AiSelectAction(self);
        if (OV_S32_AT(self, 0xd4)) {
            switch (OV_S32_AT(self, 0xd8)) {
            case 0:
                StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x3c));
                OV_S32_AT(self, 0xd8) = 2;
                break;
            case 2:
                StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x6c));
                OV_S32_AT(self, 0xd8) = 14;
                break;
            case 14:
                OV_S32_AT(self, 0xf8) = 1;
                OV_S32_AT(self, 0xa0) = 0;
                StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x34));
                OV_S32_AT(self, 0xd8) = 18;
                break;
            case 18:
                StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x38));
                OV_S32_AT(self, 0xd8) = 0;
                OV_S32_AT(self, 0xd4) = 0;
                Mem_FillZeroBytes(command, 0, 8);
                OV_S32_AT(command, 4) = -1;
                Mem_FillZeroBytes(command, 0, 8);
                OV_S32_AT(command, 4) = -1;
                OV_S8_AT(command, 0) = 1;
                BossOctoDiablo_CopyAiCommand(OV_OFF_PTR(self, 0xfc), command);
                break;
            }
        } else if (OV_S8_AT(self, 0x104)) {
            action = OV_S8_AT(self, 0x104);
            if (action < 19) {
                if (!OV_S32_AT(owner, 0xd4)) {
                    switch (action) {
                    case 1:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x38));
                        break;
                    case 2:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x3c));
                        break;
                    case 3:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x40));
                        break;
                    case 4:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x44));
                        OV_S32_AT(self, 0x88) = OV_S8_AT(self, 0x106);
                        break;
                    case 5:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x48));
                        OV_S32_AT(self, 0xc4) = 0;
                        OV_S32_AT(self, 0xc8) = 0;
                        break;
                    case 11:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x60));
                        OV_S32_AT(self, 0xc8) = 0;
                        break;
                    case 17:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x70));
                        for (i = 0; i < 4; i++) ((Self_02199f84 *)self)->arr[i] = 0;
                        break;
                    case 16:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x78));
                        break;
                    default:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x38));
                        OV_S8_AT(self, 0x104) = 1;
                        break;
                    }
                } else if (OV_S8_AT(self, 0xfc) == 6) {
                    if (action == 8)
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x54));
                    else {
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x50));
                        OV_S8_AT(self, 0x104) = 7;
                        OV_S32_AT(self, 0xcc) = 0;
                        OV_S32_AT(self, 0xd0) = 0;
                    }
                } else if (OV_S8_AT(self, 0xfc) == 8) {
                    if (action == 9) {
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x58));
                        OV_S32_AT(self, 0xcc) = 0;
                        OV_S32_AT(self, 0xd0) = 0;
                    } else {
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x5c));
                        OV_S8_AT(self, 0x104) = 10;
                        OV_S32_AT(self, 0xcc) = 0;
                        OV_S32_AT(self, 0xd0) = 0;
                    }
                } else {
                    switch (action) {
                    case 1:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x38));
                        break;
                    case 2:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x3c));
                        break;
                    case 4:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x44));
                        OV_S32_AT(self, 0x88) = OV_S8_AT(self, 0x106);
                        break;
                    case 6:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x4c));
                        break;
                    case 12:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x64));
                        OV_S32_AT(self, 0xd0) = 0;
                        break;
                    case 13:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x68));
                        OV_S32_AT(self, 0x88) = OV_S8_AT(self, 0x106);
                        OV_S32_AT(self, 0xa0) = 0;
                        break;
                    case 15:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x74));
                        OV_S32_AT(self, 0x88) = OV_S8_AT(self, 0x106);
                        break;
                    default:
                        StageStateMachine_QueueNext(self, OV_VPTR_AT(self, 0x38));
                        OV_S8_AT(self, 0x104) = 1;
                        break;
                    }
                }
                BossOctoDiablo_CopyAiCommand(OV_OFF_PTR(self, 0xfc), OV_OFF_PTR(self, 0x104));
            }
            Mem_FillZeroBytes(OV_OFF_PTR(self, 0x104), 0, 8);
            OV_S32_AT(self, 0x108) = -1;
            OV_S32_AT(self, 0xdc) = 0;
            OV_S32_AT(self, 0xe0) = 0;
        }
    }
    if (!OV_S32_AT(owner, 0xd4)) {
        OV_S32_AT(self, 0xc4)++;
        OV_S32_AT(self, 0xc8)++;
    } else {
        OV_S32_AT(self, 0xcc)++;
        OV_S32_AT(self, 0xd0)++;
    }
}
