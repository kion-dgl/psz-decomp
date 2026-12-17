// FUN_overlay_4__0212016c - readable. matched: src/ov004/FUN_overlay_4__0212016c.c
/* Initialize field HUD globals, load the sub-screen BG layer, and set display bits. */
#define OV_SELF_0212016C
#include "psz_ov004.h"

void FieldHud_CoreInitBg(void)
{
    void *p;
    g_FieldHud_CoreState[5]=0;
    g_FieldHud_CoreState[6]=0;
    g_FieldHud_CoreState[7]=0;
    g_FieldHud_CoreState[4]=0;
    g_FieldHud_CoreInitDispMask[1]=-1;
    if (!g_FieldHud_CoreState[3]) {
        p=psz_new(4);
        if (p)p=G2dBgLayer_Ctor(p);
        g_FieldHud_CoreState[3]=(int)p;
    }
    G2dBgLayer_ClearVramIfReady(OV_VPTR(g_FieldHud_CoreState[3]));
    FieldHud_CoreWriteDispRegs(0, 1, 16, 5);
    G2dBgLayer_ClearVramIfReady(OV_VPTR(g_FieldHud_CoreState[3]));
    G2dBgLayer_LoadAsync(OV_VPTR(g_FieldHud_CoreState[3]), g_FieldHud_CoreBgPath, 7, 3, 5);
    g_FieldHud_CoreState[9]=0;
    g_FieldHud_CoreState[8]=0;
    g_FieldHud_CoreState[2]=0;
    g_FieldHud_CoreState[0]=0;
    g_FieldHud_CoreState[1]=0;
    g_FieldHud_CoreInitDispMask[0]=4;
}
