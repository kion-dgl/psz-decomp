// FUN_overlay_19__0219b0b8 - readable. matched: src/ov019/FUN_overlay_19__0219b0b8.c
/* Process an incoming Dark Falz sub-event packet, rebroadcasting as host and updating remote player orb-capture state. */
#define OV_SELF_0219B0B8
#include "psz_ov019.h"

void BossDarkFalz_AiHandleSubEvent(int *ai_ctrl, signed char *sub_pkt)
{
    void *actor = OV_VPTR(ai_ctrl[1]);

    if (sub_pkt[0] == 1) {
        if (GameConfig_IsLocalPlayerContext(g_BossDarkFalz_GameConfig) == 1 &&
            OV_S8_AT(ai_ctrl, 100) != sub_pkt[1] &&
            OV_S8_AT(ai_ctrl, 112) != sub_pkt[1]) {
            BossDarkFalzVolatileCmd fwd_cmd;
            Mem_FillZeroBytes(&fwd_cmd, 0, 12);
            fwd_cmd.words[0] = -1;
            fwd_cmd.words[1] = -1;
            Mem_FillZeroBytes(&fwd_cmd, 0, 12);
            fwd_cmd.words[0] = -1;
            fwd_cmd.words[1] = -1;
            fwd_cmd.bytes[0] = sub_pkt[1];
            fwd_cmd.words[0] = OV_S32_AT(sub_pkt, 4);
            fwd_cmd.words[1] = OV_S32_AT(sub_pkt, 8);
            BossDarkFalz_BroadcastActionCmd(OV_VPTR(ai_ctrl[1]), &fwd_cmd);
        }
        if (sub_pkt[1] == 5) {
            int *orb = OV_PTR(int *, BossDarkFalz_FindOrbitOrbBySlot(actor, sub_pkt[2]));
            if (orb && orb[9] != 3 && orb[9] != 5) {
                orb[11] = OV_S32_AT(sub_pkt, 4);
                orb[9] = 6;
            }
        }
    }
}
