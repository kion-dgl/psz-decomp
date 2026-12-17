// FUN_overlay_19__0219b290 - readable. matched: src/ov019/FUN_overlay_19__0219b290.c
/* Return 1 if Dark Falz is currently busy executing a non-default AI state, or 0 if ready for a new command. */
#define OV_SELF_0219B290
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
int BossDarkFalz_AiIsBusy(unsigned int *ai_ctrl)
{
    int in_default = OV_BOOL_TEST(ai_ctrl[2] == ai_ctrl[4]);
    if (in_default == 1)
        return 0;
    if (ai_ctrl[37] == 1) {
        ai_ctrl[37] = 0;
        return 0;
    }
    return 1;
}
}
#endif
