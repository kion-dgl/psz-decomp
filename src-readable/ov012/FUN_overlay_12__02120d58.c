// FUN_overlay_12__02120d58 - readable. matched: src/ov012/FUN_overlay_12__02120d58.c
/* Clear main BG3 VRAM and synchronously load the hub background layer. */
#define OV_SELF_02120D58
#define OV012A_ARM_AT1_MI_CPUFILLFAST
#include "psz_ov012_a.h"

void CityFacA_HubBgLoadMain(void **p, void *resource) {
    void *owner;
    unsigned int size;
    void *buffer;
    owner = p[1]; size = (OV_PTR(unsigned int *, owner))[20]; buffer = G2_GetBG3ScrPtr(); AT1_MI_CpuFillFast(0, buffer, size);
    owner = p[1]; size = (OV_PTR(unsigned int *, owner))[21]; buffer = G10_GxMainBg3CharPtr(); AT1_MI_CpuFillFast(0, buffer, size);
    G2dBgLayer_LoadSync(p + 1, resource, 3, 1, 4);
}
