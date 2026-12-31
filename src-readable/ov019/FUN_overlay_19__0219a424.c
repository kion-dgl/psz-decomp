// FUN_overlay_19__0219a424 - readable. matched: src/ov019/FUN_overlay_19__0219a424.c
/* Advance an orbiting prison orb's AI state transitions (orbit -> scatter/bounce -> trap local player -> shatter). */
#define OV_SELF_0219A424
#define OV019_CUSTOM_LOCAL_PLAYER
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
void BossDarkFalz_OrbitOrbUpdateState(char *orb, char *actor)
{
    if (!OV_S32_AT(actor, 0x17c)) {
        OV_S32_AT(orb, 0x24) = 3;
        return;
    }
    switch (OV_U32_AT(orb, 0x24)) {
    case 1:
        if (BossDarkFalz_IsAirborne(actor) == 1) {
            OV_S32_AT(orb, 0x24) = 2;
            return;
        }
        if (BossDarkFalz_IsOrbScatterCommand(actor) == 1) {
            OV_S32_AT(orb, 0x24) = 4;
            OV_S32_AT(orb, 0x44) = g_BossDarkFalz_TuningTable[22];
        }
        break;
    case 4: {
        int col_handle = OV_S32_AT(orb, 0x38);
        if (col_handle != g_BossDarkFalz_InvalidCollider && ColliderPool_GetSlotState(actor, col_handle) > 0) {
            BossDarkFalzPlayerIf *player = g_BossDarkFalz_LocalPlayer;
            if (player && !Actor_IsIncapacitated(player) && !BattlePartyActor_IsDead(player)) {
                OV_S32_AT(orb, 0x24) = 5;
                player->resetWarp();
                G8Actor_BeginWarp(player);
                PartyActor_NotifyLeave(OV_S32_AT(player, 0xfc), 1);
                BossDarkFalz_SendOrbCapturePacket(actor, OV_S32_AT(orb, 0x28));
                OV_S32_AT(orb, 0x5c) = 1;
            }
        }
        if (!OV_S32_AT(actor, 0x180))
            OV_S32_AT(orb, 0x24) = 3;
        break;
    }
    case 5:
    case 6:
        if (!OV_S32_AT(actor, 0x180))
            OV_S32_AT(orb, 0x24) = 3;
        break;
    }
}
}
#endif
