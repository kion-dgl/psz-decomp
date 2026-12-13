// FUN_overlay_6__0211fdb4 - readable. matched: src/ov006/FUN_overlay_6__0211fdb4.c
/* Invoke the ending-sequence controller's active C++ member-function state handler. */
#include "psz_ov006.h"

class EndingCreditsStateObj;
typedef void (EndingCreditsStateObj::*EndingCreditsStateFn)(void);

class EndingCreditsStateObj {
public:
    EndingCreditsStateFn action;
};

#ifdef __cplusplus
extern "C" {
#endif

void EndingCredits_Tick(EndingCreditsStateObj *ctrl)
{
    (ctrl->*ctrl->action)();
}

#ifdef __cplusplus
}
#endif
