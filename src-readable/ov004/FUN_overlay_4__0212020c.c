// FUN_overlay_4__0212020c - readable. matched: src/ov004/FUN_overlay_4__0212020c.c
/* Tear down all field HUD singletons, release 2D resources, and restore display bits. */
#define OV_SELF_0212020C
#include "psz_ov004.h"

void FieldHud_CoreTeardown(void)
{
    void *p;
    g_FieldHud_CoreState[9]=0;
    g_FieldHud_CoreState[4]=0;
    FieldHud_PartyBarDestroy();
    FieldHud_SubPanelDestroy();
    FieldHud_PaletteReleaseRes(FieldHud_PaletteGetInstance());
    FieldHud_MinimapReleaseRes(FieldHud_MinimapGetInstance());
    FieldHud_TargetHudDestroy();
    FieldHud_TouchBarDestroy();
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), &g_FieldHud_CoreExitDispMask);
    G2dBgLayer_ClearVramIfReady(OV_VPTR(g_FieldHud_CoreState[3]));
    UpperSlot_TeardownAndUnregister(OV_VPTR(g_FieldHud_CoreState[3]));
    p=OV_VPTR(g_FieldHud_CoreState[3]);
    if (p) {
        if (p) {
            UiV6_TouchMenuBaseDtor(p);
            psz_delete(p);
        }
    }
    g_FieldHud_CoreState[3]=0;
    FieldHud_CoreWriteDispRegs(0, 1, 16, 5);
}
