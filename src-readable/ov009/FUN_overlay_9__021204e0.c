// FUN_overlay_9__021204e0 - readable. matched: src/ov009/FUN_overlay_9__021204e0.c
/* Destroy all filter-menu graphics and UI subobjects, then free its heap allocation. */
#include "psz_ov009.h"

void *OptionMenu_FilterMenuDeletingDtor(char *menu)
{
    unsigned int vram_size;
    void *vram_dst;

    OV_U32_AT(menu, 0) = OV_U32(g_OptionMenu_FilterMenuVtable);
    {
        int slot_idx;

        for (slot_idx = 0; slot_idx < 1; slot_idx++) {
            TextBoxCanvas_ClearSurface(menu + 60 + slot_idx * 60, 0);
            PaletteFade_Reset(menu + 60 + slot_idx * 60);
        }
    }
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), menu + 20);
    vram_size = OV_U32_AT(OV_VPTR_AT(menu, 16), 80);
    vram_dst = G2_GetBG0CharPtr();
    AT1_MI_CpuFillFast(0, vram_dst, vram_size);
    vram_size = OV_U32_AT(OV_VPTR_AT(menu, 16), 84);
    vram_dst = G2_GetBG0ScrPtr();
    AT1_MI_CpuFillFast(0, vram_dst, vram_size);
    crt_destroy_array(menu + 60, 1, 60, PaletteFade_NullCallback);
    SpriteMgr_AttachObject(menu + 24);
    UiV6_TouchMenuBaseDtor(menu + 16);
    psz_delete(menu);
    return menu;
}
