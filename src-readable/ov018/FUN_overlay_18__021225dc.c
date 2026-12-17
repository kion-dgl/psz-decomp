// FUN_overlay_18__021225dc - readable. matched: src/ov018/FUN_overlay_18__021225dc.c
/* Lazily load the looping backdrop background animation into slot 3 at depth 100. */
#define OV_SELF_021225DC
#include "psz_ov018.h"

void WirelessMenu_BackdropLoadBgAnim(int *backdrop)
{
    char *anim;
    if (backdrop[3] == -1) {
        backdrop[3] = WirelessMenu_AnimCreate(0, 0,
                                              g_WirelessMenu_BackdropResTable.bg_anim_path,
                                              g_WirelessMenu_BackdropResTable.bg_tex_path,
                                              g_WirelessMenu_BackdropResTable.bg_pltt_path, 0);
        anim = OV_CPTR(WirelessMenu_AnimGet(backdrop[3]));
        if (anim) {
            WirelessMenu_AnimSelectScene(anim, 0);
            WirelessMenu_AnimSelectClip(anim, 0, 1);
            OV_S32_AT(anim, 11176) = 100;
        }
    }
}
