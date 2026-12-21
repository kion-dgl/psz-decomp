// FUN_overlay_4__0212bc48 - readable. matched: src/ov004/FUN_overlay_4__0212bc48.c
/* Ensure player lock, wait for quest info BG load, create singleton, and update panel. */
#define OV_SELF_0212BC48
#include "psz_ov004.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldHud_QuestInfoTick(void)
{
    unsigned char *player = g_FieldHud_LocalPlayerPtr;

    if (player && OV_BOOL_TEST((OV_U32_AT(player, 592) & 1) == 0)) {
        NetPlayer_SendWarpPos(player);
        OV_U32_AT(player, 592) |= 1;
    }
    if (g_FieldHud_QuestInfoGlobal.ready == 0) {
        if (!BgLayer_IsLoaded(g_FieldHud_QuestInfoGlobal.bg_layer))
            return;
        g_FieldHud_QuestInfoGlobal.ready = 1;
        FieldHud_QuestInfoCreate();
        ScreenFade_Start(2, 1, 0);
    }
    FieldHud_QuestInfoUpdateGlobal();
}

#ifdef __cplusplus
}
#endif
