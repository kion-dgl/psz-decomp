// FUN_overlay_10__02120128 - readable. matched: src/ov010/FUN_overlay_10__02120128.c
/* Restore main BG1 control, clear BG3 screen/char VRAM, and purge the panel sprite bank. */
#define OV_SELF_02120128
#include "psz_ov010.h"

typedef struct PanelLayerHolder {
    char                padHead[4];
    WifiMenuBgLayerRes *bgLayerRes;
} PanelLayerHolder;

void WifiMenu_Panel_ReleaseGraphics(PanelLayerHolder *panel)
{
    unsigned int byteCount;
    void *vramBuf;

    WifiMenu_Panel_SetMainBg1Control(0, 1, 0, 1, 0);
    byteCount = panel->bgLayerRes->charSize;
    vramBuf = G2_GetBG3ScrPtr();
    AT1_MI_CpuFillFast(0, vramBuf, byteCount);
    byteCount = panel->bgLayerRes->screenSize;
    vramBuf = G10_GxMainBg3CharPtr();
    AT1_MI_CpuFillFast(0, vramBuf, byteCount);
    SpriteBank_PurgeKey(G2dResMgr_GetInstance(), 1);
}
