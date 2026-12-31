// FUN_overlay_12__02137b00 - readable. matched: src/ov012/FUN_overlay_12__02137b00.c
/* Clear main palette RAM and BG3 screen/character VRAM for the secondary shop menu. */
#define OV_SELF_02137B00
#include "psz_ov012_c.h"

void CityFacC_AltShop_ClearMainBg3(void **self)
{
    unsigned int size;
    void *owner;
    void *buffer;
    AT1_MI_CpuFillFast(0,OV_VPTR(0x05000000),512);
    owner=self[0];
    size=(OV012C_U32PTR(owner))[20];
    buffer=G2_GetBG3ScrPtr();
    AT1_MI_CpuFillFast(0,buffer,size);
    owner=self[0];
    size=(OV012C_U32PTR(owner))[21];
    buffer=G10_GxMainBg3CharPtr();
    AT1_MI_CpuFillFast(0,buffer,size);
}
