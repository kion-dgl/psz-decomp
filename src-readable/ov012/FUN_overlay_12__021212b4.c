// FUN_overlay_12__021212b4 - readable. matched: src/ov012/FUN_overlay_12__021212b4.c
/* Release hub assets, reset BG registers, clear VRAM, and release quest cache. */
#define OV_SELF_021212B4
#define OV012A_V_G_CITYFACA_HUBQUESTCACHEFLAG_2
#define OV012A_ARM_AT1_MI_CPUFILLFAST
#include "psz_ov012_a.h"

void CityFacA_HubTeardownScene(void **self) {
    unsigned int size;
    void *owner;
    CityFacA_HubReleaseAssets(self);
    CityFacA_HubSetMainBg1Control(0, 1, 0, 1, 0);
    AT1_MI_CpuFillFast(0, OV_VPTR(0x05000000), 512);
    size = (OV_PTR(OvVu32 *, self[1]))[20];
    AT1_MI_CpuFillFast(0, G2_GetBG3ScrPtr(), size);
    size = (OV_PTR(OvVu32 *, self[1]))[21];
    AT1_MI_CpuFillFast(0, G10_GxMainBg3CharPtr(), size);
    size = (OV_PTR(OvVu32 *, self[2]))[20];
    AT1_MI_CpuFillFast(0, G2_GetBG0CharPtr(), size);
    size = (OV_PTR(OvVu32 *, self[2]))[21];
    AT1_MI_CpuFillFast(0, G2_GetBG0ScrPtr(), size);
    owner = g_CityFacA_HubQuestCacheFlag;
    if (owner) {
        if (owner) OV012A_VCALL_DTOR1_VPTR(owner);
        g_CityFacA_HubQuestCacheFlag = 0;
    }
}
