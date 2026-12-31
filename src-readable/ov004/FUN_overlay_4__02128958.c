// FUN_overlay_4__02128958 - readable. matched: src/ov004/FUN_overlay_4__02128958.c
/* Lock local player input, lazily allocate the technique BG layer, and start async load. */
#define OV_SELF_02128958
#include "psz_ov004.h"

void FieldHud_TechMenuOpenBg(void)
{
    unsigned char *manager=g_FieldHud_LocalPlayerPtr;
    void *p;
    if (manager)OV_U32_AT(manager, 592)|=1;
    if (!g_FieldHud_TechMenuGlobal.bg_layer) {
        p=psz_new(4);
        if (p)p=G2dBgLayer_Ctor(p);
        g_FieldHud_TechMenuGlobal.bg_layer=p;
    }
    G2dBgLayer_ClearVramIfReady(g_FieldHud_TechMenuGlobal.bg_layer);
    G2dBgLayer_LoadAsync(g_FieldHud_TechMenuGlobal.bg_layer, OV_VPTR(g_FieldHud_TechBgPath), 7, 3, 5);
    g_FieldHud_TechMenuGlobal.state=0;
}
