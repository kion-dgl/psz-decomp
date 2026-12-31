// FUN_overlay_19__0219b2c0 - readable. matched: src/ov019/FUN_overlay_19__0219b2c0.c
/* Dispatch Dark Falz's pending AI command kind (0-16) to the appropriate state handler, handling airborne transitions. */
#define OV_SELF_0219B2C0
#include "psz_ov019.h"

void BossDarkFalz_AiDispatchCmd(int *ai_ctrl)
{
    switch (OV_S8_AT(ai_ctrl, 112)) {
    case 1:
    case 2:
    case 3:
        StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[13]));
        break;
    case 6:
        StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[15]));
        break;
    case 4:
    case 5:
        StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[18]));
        break;
    case 7:
        StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[19]));
        break;
    case 14:
        if (ai_ctrl[36] == 1) {
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[16]));
            ai_ctrl[36] = 0;
        } else
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[21]));
        break;
    case 11:
        if (ai_ctrl[36] == 1)
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[20]));
        else {
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[16]));
            ai_ctrl[36] = 1;
        }
        break;
    case 12:
        if (ai_ctrl[36] == 1) {
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[16]));
            ai_ctrl[36] = 0;
        } else
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[20]));
        break;
    case 13:
        if (ai_ctrl[36] == 1)
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[17]));
        else {
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[16]));
            ai_ctrl[36] = 1;
        }
        break;
    case 8:
        StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[22]));
        break;
    case 9:
        StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[23]));
        break;
    case 0:
    case 15:
    case 16:
        if (DF_BOOL_ENUM(ai_ctrl[20] == ai_ctrl[2]) == 0)
            StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[20]));
        break;
    default:
        StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[19]));
        break;
    }
    if (OV_S8_AT(ai_ctrl, 112)) {
        BossDarkFalz_AiCopyCmd(OV_OFF_PTR(ai_ctrl, 100), OV_OFF_PTR(ai_ctrl, 112));
        BossDarkFalz_ActionCmdClear(OV_OFF_PTR(ai_ctrl, 112));
    }
}
