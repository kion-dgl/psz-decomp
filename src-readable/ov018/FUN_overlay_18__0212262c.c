// FUN_overlay_18__0212262c - readable. matched: src/ov018/FUN_overlay_18__0212262c.c
/* Reload the race/class portrait animation matching the draft profile's selection. */
#define OV_SELF_0212262C
#include "psz_ov018.h"

void WirelessMenu_BackdropLoadPortrait(char *backdrop, signed char *profile_bytes)
{
    int category, scene_idx;
    unsigned int handle;
    char *anim;
    handle = OV_U32_AT(backdrop, 16);
    if (handle != ~0u) {
        WirelessMenu_AnimDestroy(handle);
        OV_U32_AT(backdrop, 16) = ~0u;
    }
    if (profile_bytes[32] < 0 || profile_bytes[32] >= 3)
        return;
    category = -1;
    scene_idx = 0;
    WirelessMenu_BackdropResolveClass(backdrop, &category, &scene_idx, profile_bytes);
    handle = WirelessMenu_AnimCreate(0x1000, 0x400,
                                     g_WirelessMenu_PortraitResTable[category].anim_path,
                                     g_WirelessMenu_PortraitResTable[category].tex_path,
                                     g_WirelessMenu_PortraitResTable[category].pltt_path, 0);
    OV_U32_AT(backdrop, 16) = handle;
    anim = OV_CPTR(WirelessMenu_AnimGet(handle));
    if (anim) {
        WirelessMenu_AnimSelectScene(anim, scene_idx);
        WirelessMenu_AnimSelectClip(anim, 0, 0);
        OV_U32_AT(anim, 11176) = 0;
        OV_S32_AT(backdrop, 20) = category;
        OV_S32_AT(backdrop, 24) = scene_idx;
    }
}
