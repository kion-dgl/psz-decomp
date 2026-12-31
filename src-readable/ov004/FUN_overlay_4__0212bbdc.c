// FUN_overlay_4__0212bbdc - readable. matched: src/ov004/FUN_overlay_4__0212bbdc.c
/* Reset player idle, send warp sync, and start async load of the quest info BG layer. */
#define OV_SELF_0212BBDC
#include "psz_ov004.h"

void FieldHud_QuestInfoOpenBg(void)
{
    unsigned char *manager=g_FieldHud_LocalPlayerPtr;
    void *p;
    if (manager) {
        OV_U32_AT(manager, 592)|=1;
        NetPlayer_SendWarpPos(manager);
        LocalPlayer_ResetIdleIfActive(manager);
    }
    g_FieldHud_QuestInfoGlobal.ready=0;
    if (!g_FieldHud_QuestInfoGlobal.bg_layer) {
        p=psz_new(4);
        if (p)p=G2dBgLayer_Ctor(p);
        g_FieldHud_QuestInfoGlobal.bg_layer=p;
    }
    G2dBgLayer_ClearVramIfReady(g_FieldHud_QuestInfoGlobal.bg_layer);
    G2dBgLayer_LoadAsync(g_FieldHud_QuestInfoGlobal.bg_layer, OV_VPTR(g_FieldHud_QuestInfoBgPath), 7, 3, 5);
}
