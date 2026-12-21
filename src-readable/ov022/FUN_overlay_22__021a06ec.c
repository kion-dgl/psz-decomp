// FUN_overlay_22__021a06ec - readable. matched: src/ov022/FUN_overlay_22__021a06ec.c
/* Enter the boss intro cutscene, locking effects and placing sub-actors by species. */
#define OV_SELF_021A06EC
#include "psz_ov022.h"

void BossMech_PhaseIntroEnter(void **self)
{
    void **owner = OV_PTR(void **, self[1]);
    void **states = OV_PTR(void **, self[2]);
    if (owner && states) {
        int event = 5;
        void **manager;
        signed char kind = *OV_PTR(signed char *, *OV_PTR(void **, owner[5]));
        if (kind == 0x3f)
            event = 5;
        else if (kind == 0x41)
            event = 4;
        manager = OV_PTR(void **, g_StageCameraMgr);
        if (manager && manager[22]) {
            void *child = manager[22];
            BOSSMECH_VCALL1_INT(child, 22, event);
        }
        BossMech_ChaosSetState(states[14], 1, 0);
        BossMech_MobiusSetState(states[13], 1, 0);
        StageActor_LockFxBit(owner, 1);
        StageActor_ClearStateFlagBit3(owner);
    }
}
